#include "server.h"
#include "database.h"

int main(int argc, ) {
    loadDatabase();
    return startServer(8080);
}