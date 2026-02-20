/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Server
*/

#include "Server.hpp"
#include <cstring>
#include <filesystem>
#include <unistd.h>


Server::Server(int port, const std::string& root)
{
    _port = port;
    _root = root; //we should also change the working dir to this one

    std::filesystem::current_path(_root); //change working dir

    _server_fd = set_up_server_socket(_port);
}

Server::~Server()
{
    close(_server_fd);

    //TODO: we should also loop over the clients and close them all
}

void Server::start()
{
    //we do the parsing,
    //choose the corresponding func that executes
}