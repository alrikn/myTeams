/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** auth
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Parser.hpp"
#include "Server.hpp"
extern "C" {
    #include "../libs/myteams/logging_server.h"
}

void Command::handle_LOGIN()
{
    std::string username = arg;
    if (username.empty()) {
        client->send_reply(client->control_fd, 501, "Username is required.");
        return;
    }

    ClientSession &user = server->get_or_create_user_by_name(username);
    client->session = user;
    client->logged_in = true;
    //todo, overwite variables of the client if the client was logged in in another sesssion

    server_event_user_logged_in(client->session.uuid_str.c_str());
    client->send_reply(client->control_fd, 200, "Login successful. Welcome, " + username + ". Your UUID is " + client->session.uuid_str);
}