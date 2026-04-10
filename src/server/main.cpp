/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** main
*/

#include "Server.hpp"
#include <cstdlib>
#include <filesystem>

int main(int argc, char **argv)
{
    int port = 4242;
    std::string path = std::filesystem::current_path();

    if (argc != 2) {
        std::cerr << "USAGE: " << argv[0] << " port" << std::endl;
        return 84;
    }
    port = atoi(argv[1]);

    Server ftp_server = Server(port);
    ftp_server.run(); //will run the poll loop
}