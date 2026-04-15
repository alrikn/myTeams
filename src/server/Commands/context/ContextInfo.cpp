/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** ContextHandle
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Environment.hpp"
#include "Map.hpp"
#include "Server.hpp"

extern "C" {
    #include "../libs/myteams/logging_server.h"
}

void display_current_context(Connexion *client)
{
    if (!client->session.current_place) {
        client->send_reply(DEFAULT_SUCCESS, "You are currently not in any context.");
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
    client->send_reply(DEFAULT_SUCCESS, context_info);
}


void handle_INFO(Server &server, Connexion &client, std::vector<std::string>& args)
{
    //based on the context, display details of the current resource
    if (client.session.current_place) {
        display_current_context(&client);
    } else {
        //user_uuid user_name user_status
        std::string info_message = client.session.uuid_str + "|" + client.session.username + "|" + (client.session.logged_in ? "1" : "0") + "\n";
        client.send_reply(USER_DISPLAY, info_message);
    }
}

void print_list_teams(Connexion &client)
{
    std::string list_message;
    for (const auto& team : client.session.teams) {
        list_message += team->get_uuid_str() + "|" + team->get_name() + "|" + team->get_description() + "\n";
    }
    client.send_reply(TEAMS_DISPLAY, list_message);
}

void print_list_channels(Connexion &client)
{
    std::string list_message;
    auto sub_places = client.session.current_place->get_sub_places();
    for (const auto& sub_place : sub_places) {
        list_message += sub_place->get_uuid_str() + "|" + sub_place->get_name() + "|" + sub_place->get_description() + "\n";
    }

    client.send_reply(CHANNELS_DISPLAY, list_message);
}

void print_list_threads(Connexion &client)
{
    std::string list_message;
    auto sub_places = client.session.current_place->get_sub_places();
    //todo, fix this
    for (const auto& sub_place : sub_places) {
        list_message += sub_place->get_uuid_str() + "|" + "creator_uuid" + "|" + "timestamp" + "|" + sub_place->get_name() + "|" + sub_place->get_description() + "\n";
    }

    client.send_reply(THREADS_DISPLAY, list_message);
}

void print_list_replies(Connexion &client)
{
    std::string list_message;
    auto messages = client.session.current_place->get_messages();
    //todo, fix this
    //for (const auto& message : messages) {
    //    list_message += "thread_uuid" + "|" + "creator_uuid" + "|" + "timestamp" + "|" + message + "\n";
    //}

    client.send_reply(REPLIES_DISPLAY, list_message);
}

void handle_LIST(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (!client.session.current_place) {
        print_list_teams(client);
        return;
    }
    switch (client.session.current_place->get_type()) {
        case TYPE::TEAM:
            print_list_channels(client);
            break;
        case TYPE::CHANNEL:
            print_list_threads(client);
            break;
        case TYPE::THREAD:
            print_list_replies(client);
            break;
        default:
            client.send_reply(FAILURE, "Invalid context.");
            break;
    }
}


