/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** ContextHandle
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Server.hpp"

extern "C" {
    #include "../libs/myteams/logging_server.h"
}

void display_current_context(Connexion *client)
{
    if (!client->session.current_place) {
        client->send_reply(client->control_fd, 200, "You are currently not in any context.");
        return;
    }
    std::string context_info = "Current context:\n";
    context_info += "Type: ";
    switch (client->session.current_place->get_type()) {
        case TYPE::TEAM:
            context_info += "Team\n";
            break;
        case TYPE::CHANNEL:
            context_info += "Channel\n";
            break;
        case TYPE::THREAD:
            context_info += "Thread\n";
            break;
        default:
            context_info += "Unknown\n";
            break;
    }
    context_info += "Name: " + client->session.current_place->get_name() + "\n";
    context_info += "Description: " + client->session.current_place->get_description() + "\n";
    client->send_reply(client->control_fd, 200, context_info);
}


void Command::handle_INFO()
{
    //based on the context, display details of the current resource
    if (client->session.current_place) {
        display_current_context(client);
    } else {
        std::string info_message = "User info:\n";
        info_message += "Username: " + client->session.username + "\n";
        info_message += "UUID: " + client->session.uuid_str + "\n";
        client->send_reply(client->control_fd, 200, info_message);
    }
}