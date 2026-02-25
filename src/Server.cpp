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
#include <iostream>
#include <unistd.h>
#include "Command.hpp"
#include "Parser.hpp"


Server::Server(int port, const std::string& root)
{
    _port = port;
    _root = root; //we should also change the working dir to this one
    std::cout << "port = " << _port << " , working dir = " << _root << std::endl;

    std::filesystem::current_path(_root); //change working dir

    _server_fd = set_up_server_socket(_port);
    add_fd(_fds, _server_fd);
}

Server::~Server()
{
    close(_server_fd);

    //TODO: we should also loop over the clients and close them all
}

//Todo, have client destructor
void Server::remove_client(int client_fd)
{
    _clients.erase(client_fd);

    for (size_t i = 0; i < _fds.size(); ++i) {
        if (_fds[i].fd == client_fd) {
            _fds.erase(_fds.begin() + i);
            break;
        }
    }
}

void Server::accept_new_client()
{
    //Client new_client;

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
    //new_client.control_fd = client_fd;
    _clients[client_fd].control_fd = client_fd;
    _clients[client_fd].ftp_root = _root;
    //std::cout << "_clients[client_fd].cwd = " << _clients[client_fd].cwd << std::endl;
    _clients[client_fd].send_reply(client_fd, 220, "Service ready for new user.");
}

//todo, put in command class and make it a map instead of switch case
void Server::handle_client_event(int client_fd)
{
    Client &client = _clients.at(client_fd);
    char buf[4096];
    ssize_t n = read(client_fd, buf, sizeof(buf));
    size_t pos;

    if (n <= 0) { //client disc
        remove_client(client_fd);
        return;
    }

    client.cmd_buffer.append(buf, n);
    pos = client.cmd_buffer.find("\r\n"); //this is CRLF
    while ((pos) != std::string::npos) { //while loop cus they can be sending multiple commands at same time
        std::string line = client.cmd_buffer.substr(0, pos);
        client.cmd_buffer.erase(0, pos + 2);

        Command cmd = parse_command(line);
        switch (cmd.cmd) {
            case Cmd::NOOP:
                handle_NOOP(*this, client);
                break;
            case Cmd::QUIT:
                handle_QUIT(*this, client);
                return;
            case Cmd::USER:
                handle_USER(*this, client, cmd.arg);
                break;
            case Cmd::PASS:
                handle_PASS(*this, client, cmd.arg);
                return;
            case Cmd::PWD:
                handle_PWD(*this, client);
                break;
            case Cmd::PASV:
                handle_PASV(*this, client);
                break;
            case Cmd::LIST:
                handle_LIST(*this, client);
                break;
            case Cmd::CWD:
                handle_CWD(*this, client, cmd.arg);
                break;
            case Cmd::DELE:
                handle_DELE(*this, client, cmd.arg);
                break;
            case Cmd::CDUP:
                handle_CDUP(*this, client);
                break;
            case Cmd::RETR:
                handle_RETR(*this, client, cmd.arg);
                break;
            //case Cmd::PORT:
            //case Cmd::HELP:
            //case Cmd::STOR:
            //case Cmd::UNKNOWN:
            default:
                std::cout << "Unknown command = " << line << std::endl;
                client.send_reply(client_fd, 500, "Command not implemented.");
                break;
            }
        pos = client.cmd_buffer.find("\r\n");
    }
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