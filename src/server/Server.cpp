/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Server
*/

#include "Server.hpp"
#include "ClientManager.hpp"
#include <cerrno>
#include <cstdlib>
#include <csignal>
#include <cstring>
#include <iostream>
#include <unordered_set>
#include <unistd.h>
#include "Command.hpp"

extern volatile sig_atomic_t g_shutdown_requested;
#include "Map.hpp"
#include "Parser.hpp"


Server::Server(int port)
{
    _port = port;
    std::cout << "port = " << _port  << std::endl;

    _server_fd = set_up_server_socket(_port);
    add_fd(_fds, _server_fd);

    // load the last known state before accepting clients so the runtime starts updated
    load_state();
}

Server::~Server()
{
    // persist first: the whole point of shutdown is to preserve the in memory model
    save_state();

    // then let the current connection objects clean up their file descriptors
    _clients.clear();

    if (_server_fd >= 0)
        close(_server_fd);
}

void Server::sync_active_sessions_to_registry()
{
    for (auto &[fd, client] : _clients) {
        (void)fd;
        if (!client.logged_in || client.session.uuid_str.empty())
            continue;

        UserSession *registry_user = find_user_by_uuid(client.session.uuid_str);
        if (!registry_user)
            continue;

        // keep persistent user data in sync with what the live connection changed
        registry_user->username = client.session.username;

        // always rebuild memberships from runtime team pointers so new joins are never missed :)))
        //registry_user->team_uuids.clear();
        //{
        //    std::unordered_set<std::string> seen_team_uuids;
//
        //    for (const auto &team_ptr : client.session.teams) {
        //        if (!team_ptr)
        //            continue;
//
        //        const std::string team_uuid = team_ptr->get_uuid_str();
        //        if (seen_team_uuids.insert(team_uuid).second)
        //            registry_user->team_uuids.push_back(team_uuid);
        //    }
        //}
//
        registry_user->teams = client.session.teams;
        registry_user->private_messages = client.session.private_messages;
        registry_user->logged_in = true;
    }
}

void Server::remove_client(int client_fd)
{
    auto client_it = _clients.find(client_fd);
    if (client_it != _clients.end() && client_it->second.logged_in) {
        UserSession *session = find_user_by_uuid(client_it->second.session.uuid_str);
        if (session) {
            session->username = client_it->second.session.username;

            //session->team_uuids.clear();
            //{
            //    std::unordered_set<std::string> seen_team_uuids;
//
            //    for (const auto &team_ptr : client_it->second.session.teams) {
            //        if (!team_ptr)
            //            continue;
//
            //        const std::string team_uuid = team_ptr->get_uuid_str();
            //        if (seen_team_uuids.insert(team_uuid).second)
            //            session->team_uuids.push_back(team_uuid);
            //    }
            //}

            session->teams = client_it->second.session.teams;
            session->private_messages = client_it->second.session.private_messages;
            session->logged_in = false;
        }
    }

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
    //Connexion new_client;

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
    //_clients[client_fd].ftp_root = _root;
    //std::cout << "_clients[client_fd].cwd = " << _clients[client_fd].cwd << std::endl;
    _clients[client_fd].send_reply(DEFAULT_SUCCESS, "Service ready for new user.");
}

void Server::handle_client_event(int client_fd)
{
    Connexion &client = _clients.at(client_fd);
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
        _command.execute_command(*this, client, line); //this is where the magic happens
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
    }
}

/*
- we have a main poll loop that monitors server socket + all client contol socket

*/
void Server::run()
{
    while (!g_shutdown_requested) {
        //-1 will mean that we only unblock when there is smth that we have received
        if (poll(_fds.data(), _fds.size(), -1) < 0) {
            if (errno == EINTR && g_shutdown_requested)
                break;
            perror("poll");
            break;
        }

        handle_event();
    }
}