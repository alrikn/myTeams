/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** TeamCommands
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Server.hpp"

void Command::handle_CREATE()
{
    //based on the context, create the sub resource
    //for now we will just create teams, we will add channels and threads later
    std::istringstream iss(arg);
    std::string team_name;
    std::getline(iss, team_name, ' '); //get the first word as the team name
    std::string team_description;
    std::getline(iss, team_description); //get the rest of the line as the team description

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
    uuid_unparse(team->uuid, team->uuid_str.data());
    server->_teams_by_uuid[team->uuid_str] = team;

    client->send_reply(client->control_fd, 200, "Team created with UUID: " + team->uuid_str);
}