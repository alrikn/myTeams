/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Commands
*/

#include "Server.hpp"
#include <algorithm>
#include <unistd.h>


void handle_USER(Server& server, Client& client, const std::string& arg)
{
    //we check what the user is in pass
    if (arg.empty()) {
        client.send_reply(client.control_fd, 501, "Syntax error in parameters.");
        return;
    }

    client.username = arg;
    client.logged_in = false;

    client.send_reply( client.control_fd, 331, "User name okay, need password." );
}

void handle_PASS(Server& server, Client& client, const std::string& arg)
{
    if (client.username.empty()) {
        client.send_reply(client.control_fd, 503, "Login with USER first.");
        return;
    }
    std::string temp_user = client.username;
    std::transform(temp_user.begin(), temp_user.end(), temp_user.begin(), ::toupper);
    if (temp_user == "ANONYMOUS") {
        client.logged_in = true;
        client.cwd = "/";//our directory
        client.send_reply(client.control_fd, 230, "Login successful.");
    } else {
        client.send_reply(client.control_fd, 530, "Login incorrect.");
    }
}

void handle_NOOP(Server& server, Client& client)
{
    client.send_reply(client.control_fd, 200, "Command okay.");
}

void handle_QUIT(Server& server, Client& client)
{
    //have destructor of cliebt send reply
    //client.send_reply(client.control_fd, 221, "Service closing control connection.");
    server.remove_client(client.control_fd);
    //client.~Client();
}

void handle_PWD(Server& server, Client& client)
{
    if (!client.logged_in) {
        client.send_reply(client.control_fd, 530, "User not logged in.");
        return;
    }
    std::string reply = "\"" + client.cwd + "\" created.";
    client.send_reply(client.control_fd, 257, reply);
}

void handle_PASV(Server& server, Client& client)
{
    auto [listen_fd, listen_addr] = handle_pasv_socket(client.control_fd);
    client.pasv_listen_fd = listen_fd;
    client.pasv_addr = listen_addr;
    send_pasv_address(client);
}

