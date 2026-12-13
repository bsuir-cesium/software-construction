#include "../include/server.hpp"
#include <csignal>
#include <cstdlib>

std::unique_ptr<Server> g_server;

void signal_handler(int signal) {
    if (g_server) {
        g_server->stop();
        std::exit(0);
    }
}

int main(int argc, char* argv[]) {
    int port = 8080;
    std::string data_dir = "data";

    if (argc > 1) {
        port = std::atoi(argv[1]);
    }

    if (argc > 2) {
        data_dir = argv[2];
    }

    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    g_server = std::make_unique<Server>(port, data_dir);
    g_server->run();

    return 0;
}
