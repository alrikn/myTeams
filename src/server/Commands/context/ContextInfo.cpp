/*
** EPITECH PROJECT, 2026
** my_teams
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
    if (!client->session->current_place) {
        client->send_reply(FAILURE, "You are currently not in any context.");
        return;
    }
    std::string context_info;
    int code = 0;
    switch (client->session->current_place->get_type()) {
        case TYPE::TEAM:
            code = INFO_TEAM_DISPLAY;
            break;
        case TYPE::CHANNEL:
            code = INFO_CHANNEL_DISPLAY;
            break;
        case TYPE::THREAD:
            code = INFO_THREAD_DISPLAY;
            break;
        default:
            context_info = "info does not know where it is\n";
            code = FAILURE;
            break;
    }
    context_info = client->session->current_place->get_uuid_str() + "|" + client->session->current_place->get_name() + "|" + client->session->current_place->get_description();
    client->send_reply(code, context_info);
}


void handle_INFO(Server &server, Connexion &client, std::vector<std::string>& args)
{
    //based on the context, display details of the current resource
    if (client.session->current_place) {
        display_current_context(&client);
    } else {
        //user_uuid user_name user_status
        std::string info_message = client.session->uuid_str + "|" + client.session->username + "|" + (client.session->logged_in ? "1" : "0");
        client.send_reply(INFO_USER_DISPLAY, info_message);
    }
}

void print_list_teams(Server &server, Connexion &client)
{
    std::string list_message;
    for (const auto& team : server._teams_by_uuid) {
        list_message += team.second->get_uuid_str() + "|" + team.second->get_name() + "|" + team.second->get_description() + "\n";
    }
    client.send_reply(TEAMS_DISPLAY, list_message);
}

void print_list_channels(Connexion &client)
{
    std::string list_message;
    auto sub_places = client.session->current_place->get_sub_places();
    for (const auto& sub_place : sub_places) {
        list_message += sub_place->get_uuid_str() + "|" + sub_place->get_name() + "|" + sub_place->get_description() + "\n";
    }

    client.send_reply(CHANNELS_DISPLAY, list_message);
}

void print_list_threads(Connexion &client)
{
    std::string list_message;
    auto sub_places = client.session->current_place->get_sub_places();
    //todo, fix this
    for (const auto& sub_place : sub_places) {
        list_message += sub_place->get_uuid_str() + "|" + sub_place->get_author_uuid() + "|" + std::to_string(sub_place->get_timestamp()) + "|" + sub_place->get_name() + "|" + sub_place->get_description() + "\n";
    }

    client.send_reply(THREADS_DISPLAY, list_message);
}

void print_list_replies(Connexion &client)
{
    std::string list_message;
    auto messages = client.session->current_place->get_messages();
    std::string thread_uuid = client.session->current_place->get_uuid_str();
    for (const auto& message : messages) {
        list_message += thread_uuid + "|" + message.author_uuid + "|" + std::to_string(message.timestamp) + "|" + message.body + "\n";
    }

    client.send_reply(REPLIES_DISPLAY, list_message);
}

void handle_LIST(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (!client.session->current_place) {
        print_list_teams(server, client);
        return;
    }
    switch (client.session->current_place->get_type()) {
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


