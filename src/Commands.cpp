/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Commands
*/

#include "Server.hpp"


void handle_USER(Server& server, Client& client, const std::string&)
{
    //placeholder
}

void handle_PASS(Server& server, Client& client, const std::string&)
{
    //placeholder
}

void handle_NOOP(Server& server, Client& client)
{
    server.send_reply(client.control_fd, 200, "Command okay.");
}

void handle_QUIT(Server& server, Client& client)
{
    server.send_reply(client.control_fd, 221, "Service closing control connection.");
    server.remove_client(client.control_fd);
}
