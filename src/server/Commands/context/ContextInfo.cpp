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


void handle_INFO(Server &server, Connexion &client, std::vector<std::string>& args)
{
    //based on the context, display details of the current resource
    if (client.session.current_place) {
        display_current_context(&client);
    } else {
        std::string info_message = "User info:\n";
        info_message += "Username: " + client.session.username + "\n";
        info_message += "UUID: " + client.session.uuid_str + "\n";
        client.send_reply(client.control_fd, 200, info_message);
    }
}

void handle_LIST(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (!client.session.current_place) {
        //we print all the teams that the user belongs to, since that is the only thing we can list without a context
        std::string list_message = "Teams you belong to:\n";
        for (const auto& team : client.session.teams) {
            list_message += "- " + team->get_name() + " (" + team->get_uuid_str() + ")\n";
        }
        client.send_reply(client.control_fd, 200, list_message);
        return;
    }
    std::string list_message = "List of sub-resources:\n";
    auto sub_places = client.session.current_place->get_sub_places();
    for (const auto& sub_place : sub_places) {
        list_message += "- " + sub_place->get_name() + " (" + sub_place->get_uuid_str() + ")\n";
    }
    client.send_reply(client.control_fd, 200, list_message);
}


