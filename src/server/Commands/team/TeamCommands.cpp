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
    #include "../../../../libs/myteams/logging_server.h"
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
        if (pair.second->get_name() == team_name) {
            client->send_reply(client->control_fd, 400, "A team with this name already exists.");
            return;
        }
    }

    //now we add the team to the server list of teams and to teh user who made the team

    auto team = std::make_shared<Team>(team_name, team_description);
    server->_teams_by_uuid[team->get_uuid_str()] = team;

    client->session.teams.push_back(team);

    //debug
    //printf("Team created with name: %s, description: %s, uuid: %s\n", team_name.c_str(), team_description.c_str(), team->get_uuid_str().c_str());
    server_event_team_created(team->get_uuid_str().c_str(), team_name.c_str(), client->session.uuid_str.c_str());
    client->send_reply(client->control_fd, 200, "Team created with UUID: " + team->get_uuid_str());
}
