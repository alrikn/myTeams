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
    add_fd(_fds, _server_fd);
}

Server::~Server()
{
    close(_server_fd);

    //TODO: we should also loop over the clients and close them all
}

/*
- we have a main poll loop that monitors server socket + all client contol socket

*/
void Server::run()
{
    while (true) {
        //-1 will mean that we only unblock when there is smth that we have received
        if (poll(_fds.data(), _fds.size(), -1) < 0) {
            perror("poll");
            break;
        }
        //taken from bootsrap, we'll have to deal with that
        //handle_connections(_fds, _server_fd);
    }
}