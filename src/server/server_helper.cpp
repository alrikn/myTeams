/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Server_socket
** this file is just to handle some of the ugly code that the server class needs to use
*/

#include <cstdio>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <sys/poll.h>
#include <sys/stat.h>
#include <unistd.h>
#include <netinet/in.h>
#include "ClientManager.hpp"
#include "Server.hpp"

extern "C" {
    #include "../../libs/myteams/logging_server.h"
}

/**
 * Funcs taken from bootstrap (i may move them around later)
 *
*/
int Server::create_server_socket()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    //AF_INET : IPv4 protocol
    //SOCK_STREAM: TCP socket
    if (server_fd < 0) {
        perror("socket");
        throw std::runtime_error("socket");
    }

    int opt = 1;
    //what happens here:
    //when our server closes, the os keep the port in a state called TIME_WAIT for a few minutes
    //we are overriding that with our command SO_REUSEADDR to let us reeuse it immediately
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    return server_fd;

}

sockaddr_in Server::bind_socket(int port, int server_fd)
{
    sockaddr_in addr; //describing the stock addr


    memset(&addr, 0, sizeof(addr));

    addr.sin_family = AF_INET; //must match what we used in sockeyt
    addr.sin_port = htons(port); //Host TO Network Short (apperently this changes the endian type to be whatever the network needs it to be (BE))
    addr.sin_addr.s_addr = INADDR_ANY; //listen to all local interface


    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) { //assigns name (name is Ip + PORT) to the socket (essentially attaches the socket to the port)
        //diff between port and socket:
        //socket is smth that can send and rcv data (sockets use ports)
        //port is just a number
        perror("bind");
        throw std::runtime_error("bind");
    }
    return addr;
}

void Server::socket_listen(int server_fd)
{
    if (listen(server_fd, 10) < 0) { //turns socket in passive listening socket (with a queue of 10)
        //this little thing makes it able to accept connection s and queue connection requests
        perror("listen");
        throw std::runtime_error("listen");
    }
}

int Server::set_up_server_socket(int port)
{
    int server_fd = create_server_socket();

    bind_socket(port, server_fd);

    socket_listen(server_fd);
    return server_fd;
}

void Server::add_fd(std::vector<pollfd>& fds, int fd)
{
    pollfd p;
    p.fd = fd;
    p.events = POLLIN; //tell me when smth is availabe to read?
    p.revents = 0;
    fds.push_back(p);
}


std::shared_ptr<UserSession> Server::find_user_by_uuid(const std::string &uuid)
{
    auto it = _users_by_uuid.find(uuid);
    if (it != _users_by_uuid.end()) {
        return it->second;
    }
    return nullptr;
}

std::shared_ptr<UserSession> Server::get_or_create_user_by_name(const std::string &name)
{
    auto uuid_it = _uuid_by_name.find(name);
    if (uuid_it != _uuid_by_name.end()) {
        return _users_by_uuid.at(uuid_it->second);
    }
    auto new_client = std::make_shared<UserSession>();

    new_client->uuid_str = generate_uuid_string();
    uuid_parse(new_client->uuid_str.c_str(), new_client->uuid);
    new_client->username = name;
    //new_client->logged_in = true; not necessarily
    _users_by_uuid[new_client->uuid_str] = new_client;
    _uuid_by_name[name] = new_client->uuid_str;
    server_event_user_created(new_client->uuid_str.c_str(), name.c_str());
    return _users_by_uuid.at(new_client->uuid_str);
}

std::string Server::generate_uuid_string()
{
    uuid_t uuid;
    uuid_generate(uuid);
    char uuid_str[37];
    uuid_unparse(uuid, uuid_str);
    return std::string(uuid_str);
}

/**
 * End of funcs from bootstrap
 *
*/
