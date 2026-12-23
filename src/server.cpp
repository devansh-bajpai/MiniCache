#include <netinet/in.h>
#include <unistd.h>
#include <sys/socket.h>
#include "commands.h"
#include <thread>

using namespace std;

void handle_client(int client_fd) {
    Session session;
    session.authenticated = false;

    char buffer[1024];
    string pending;

    while(true){
        int bytes = recv(client_fd, buffer, sizeof(buffer), 0);

        if(bytes <= 0) break;

        pending.append(buffer, bytes);
        size_t pos;

        while((pos = pending.find('\n')) != string::npos){
            string input = pending.substr(0, pos);

            pending.erase(0, pos+1);
            
            string response = executeCommand(input, session);
            send(client_fd, response.c_str(), response.size(), 0);
        }
    }

    close(client_fd);
}

int startServer(int port){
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

        thread(handle_client, client_fd).detach();
    }

    close(server_fd);
    return 0;
}