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

    if (argc >= 2)
        port = atoi(argv[1]);
    if (argc == 3)
        path = argv[2];

    Server ftp_server = Server(port, path);
    ftp_server.run(); //will run the poll loop
}