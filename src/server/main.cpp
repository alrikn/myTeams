/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** main
*/

#include "Server.hpp"
#include <cstdlib>
#include <csignal>
#include <iostream>
#include <filesystem>

volatile sig_atomic_t g_shutdown_requested = 0;

static void handle_sigint(int)
{
    g_shutdown_requested = 1;
}

int main(int argc, char **argv)
{
    int port = 4242;
    std::string path = std::filesystem::current_path();

    if (argc != 2) {
        std::cerr << "USAGE: " << argv[0] << " port" << std::endl;
        return 84;
    }
    port = atoi(argv[1]);

    std::signal(SIGINT, handle_sigint);
    std::signal(SIGTERM, handle_sigint);
    std::signal(SIGPIPE, SIG_IGN);

    Server ftp_server = Server(port);
    ftp_server.run(); //will run the poll loop
}