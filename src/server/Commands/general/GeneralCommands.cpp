/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** GeneralCommands
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Map.hpp"
#include "Parser.hpp"
#include "Server.hpp"
extern "C" {
    #include "../libs/myteams/logging_server.h"
}

void handle_HELP(Server &server, Connexion &client, std::vector<std::string>& args)
{
    std::string help_message = "Available commands:\n";
    for (const auto& pair : cmd_map) {
        help_message += pair.first + "  ";
    }
    help_message += "\n";
    client.send_reply(DEFAULT_SUCCESS, help_message);
}

//Display the list of users, for each user display a line with the format "user_uuid user_name user_status", users statues being 0 for offline and 1 for online
void handle_USERS(Server &server, Connexion &client, std::vector<std::string>& args)
{
    std::string users_list;
    for (const auto& pair : server._users_by_uuid) {
        users_list += pair.second.uuid_str + " " + pair.second.username + " " + std::to_string(pair.second.logged_in) + "\n";
    }
    client.send_reply(USERS_DISPLAY, users_list);
}