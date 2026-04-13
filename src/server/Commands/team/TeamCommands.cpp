/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** TeamCommands
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Server.hpp"

extern "C" {
    #include "../libs/myteams/logging_server.h"
}

void Command::handle_CREATE()
{
    //based on the context, create the sub resource
    //for now we will just create teams, we will add channels and threads later
    std::istringstream iss(arg);
    std::string team_name;
    std::getline(iss, team_name, ' '); //get the first word as the team name
    std::string team_description;
    std::getline(iss, team_description); //get the rest of the line as the team description

    if (team_name.empty() || team_description.empty()) {
        client->send_reply(client->control_fd, 400, "Team name and description cannot be empty.");
        return;
    }
    //check if a team with the same name already exists
    for (const auto& pair : server->_teams_by_uuid) {
        if (pair.second->team_name == team_name) {
            client->send_reply(client->control_fd, 400, "A team with this name already exists.");
            return;
        }
    }

    auto team = std::make_shared<Team>();
    team->team_name = team_name;
    team->team_description = team_description;
    uuid_generate(team->uuid);
    char uuid_buf[37]; // 36 chars + null terminator
    uuid_unparse(team->uuid, uuid_buf);
    team->uuid_str = uuid_buf;
    server->_teams_by_uuid[team->uuid_str] = team;

    //debug
    //printf("Team created with name: %s, description: %s, uuid: %s\n", team_name.c_str(), team_description.c_str(), team->uuid_str.c_str());
    server_event_team_created(team->uuid_str.c_str(), team_name.c_str(), client->session.uuid_str.c_str());
    client->send_reply(client->control_fd, 200, "Team created with UUID: " + team->uuid_str);
}