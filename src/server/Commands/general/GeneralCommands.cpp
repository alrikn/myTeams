/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** GeneralCommands
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Parser.hpp"
#include "Server.hpp"
extern "C" {
    #include "../libs/myteams/logging_server.h"
}

void Command::handle_HELP()
{
    std::string help_message = "Available commands:\n";
    for (const auto& pair : cmd_map) {
        help_message += pair.first + "  ";
    }
    help_message += "\n";
    client->send_reply(client->control_fd, 200, help_message);
}