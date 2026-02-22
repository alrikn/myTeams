/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Server
*/

#include "Server.hpp"
#include "Client.hpp"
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

void Server::accept_new_client()
{
    Client new_client;

    //whats going on:
    //Takes the first waiting client from the queue
    //Creates a new socket dedicated to that client
    //Returns a new file descriptor
    sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    //accept removes the request(client) from the queue
    //and a new socket is created, and from all this we got a  new file descriptor
    int client_fd = accept(_server_fd, (struct sockaddr*)&client_addr, &client_len);

    add_fd(_fds, client_fd);
    //we should probably add more stuff inside the client
    _clients[client_fd] = new_client;
}

void Server::handle_client_event(int client_fd)
{
    //TODO
}

void Server::handle_event()
{
    for (size_t i = 0; i < _fds.size(); ++i) {
        if (!(_fds[i].revents & POLLIN)) //check if an event happened that we can read
            continue;

        if (_fds[i].fd == _server_fd) { //this means that there is a new client we need to acces
            accept_new_client();
        } else {//otherwise it means that the client sent us smth, so we read it
            handle_client_event(_fds[i].fd);
        }
        //TODO: figure out when is a good time to delete a client
    }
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

        handle_event();
    }
}