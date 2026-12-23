#include <netinet/in.h>
#include <unistd.h>
#include <sys/socket.h>
#include "commands.h"
#include <thread>

#include <openssl/ssl.h>
#include <openssl/err.h>
#include <stdexcept>
#include <csignal>

using namespace std;

SSL_CTX* createTLSContext(){

    SSL_CTX* ctx = SSL_CTX_new(TLS_server_method());

    if(!ctx)
        throw runtime_error("TLS context creation failed");

    if(SSL_CTX_set_min_proto_version(ctx, TLS1_2_VERSION) != 1 ||
       SSL_CTX_use_certificate_chain_file(
           ctx, "certs/server.crt") != 1 ||
       SSL_CTX_use_PrivateKey_file(
           ctx, "certs/server.key", SSL_FILETYPE_PEM) != 1 ||
       SSL_CTX_check_private_key(ctx) != 1){

        ERR_print_errors_fp(stderr);
        SSL_CTX_free(ctx);

        throw runtime_error("TLS configuration failed");
    }

    return ctx;
}


void handle_client(int client_fd, SSL_CTX* ctx) {
    SSL* ssl = SSL_new(ctx);

    if(!ssl){
        close(client_fd);
        return;
    }

    if(SSL_set_fd(ssl, client_fd) != 1 ||
       SSL_accept(ssl) != 1){

        SSL_free(ssl);
        close(client_fd);
        return;
    }

    Session session;
    session.authenticated = false;

    char buffer[1024];
    string pending;

    bool connected = true;

    while(true){
        int bytes = SSL_read(ssl, buffer, sizeof(buffer));

        if(bytes <= 0){
            if(SSL_get_error(ssl, bytes) == SSL_ERROR_ZERO_RETURN)
                SSL_shutdown(ssl);

            break;
        }

        pending.append(buffer, bytes);
        size_t pos;

        while((pos = pending.find('\n')) != string::npos){
            string input = pending.substr(0, pos);

            pending.erase(0, pos+1);
            
            string response = executeCommand(input, session);
            size_t written;

            if(SSL_write_ex(
                ssl,
                response.data(),
                response.size(),
                &written
            ) != 1){
                connected = false;
                break;
            }
        }
    }

    SSL_free(ssl);
    close(client_fd);
}

int startServer(int port){
    signal(SIGPIPE, SIG_IGN);
    SSL_CTX* ctx = createTLSContext();

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    int opt = 1;

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
                   &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        close(server_fd);
        return 1;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        return 1;
    }
    if (listen(server_fd, 10) < 0) {
        perror("Listen failed");
        close(server_fd);
        return 1;
    }

    while(true){
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) {
            if (errno == EINTR) continue;

            perror("Accept failed");
            close(server_fd);
            return 1;
        }

        thread(handle_client, client_fd, ctx).detach();
    }

    close(server_fd);
    return 0;
}