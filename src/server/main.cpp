/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** myteams_server main
*/

#include "Server.hpp"

#include <cstdlib>
#include <iostream>

int main(int argc, char **argv)
{
    if (argc != 2) {
        std::cout << "USAGE: " << argv[0] << " port" << std::endl;
        return 84;
    }

    int port = std::atoi(argv[1]);
    if (port <= 0 || port > 65535) {
        std::cout << "Invalid port" << std::endl;
        return 84;
    }

    try {
        Server server(port);
        server.run();
    } catch (const std::exception &e) {
        std::cout << "Server error: " << e.what() << std::endl;
        return 84;
    }
    return 0;
}
