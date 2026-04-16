/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** Subscription
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Environment.hpp"
#include "Server.hpp"
#include <memory>


void handle_SUBSCRIBE(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (args.size() != 1) {
        client.send_reply(FAILURE, "SUBSCRIBE command requires team_uuid");
        return;
    }
    std::string team_uuid = args[0];
    auto team = server._teams_by_uuid.find(team_uuid);
    if (team == server._teams_by_uuid.end()) {
        client.send_reply(UNKNOWN_TEAM, team_uuid);
        return;
    }
    //check if client already belongs to the team
    for (const auto& t : client.session.teams) {
        if (t->get_uuid_str() == team_uuid) {
            client.send_reply(ALREADY_EXIST, "Already subscribed to this team");
            return;
        }
    }
    client.session.teams.push_back(team->second);
    //client.session.team_uuids.push_back(team_uuid);
    client.send_reply(SUBSCRIBE_SUCCESS, client.session.uuid_str + "|" + team_uuid);
}

void handle_UNSUBSCRIBE(Server &server, Connexion &client, std::vector<std::string> &args)
{
    if (args.size() != 1) {
        client.send_reply(FAILURE, "UNSUBSCRIBE command requires team_uuid");
        return;
    }
    std::string team_uuid = args[0];
    //check that cleint belongs to the team
    bool found = false;
    for (size_t i = 0; i < client.session.teams.size(); i++) {
        if (client.session.teams[i]->get_uuid_str() == team_uuid) {
            client.session.teams.erase(client.session.teams.begin() + i);
            //client.session.team_uuids.erase(client.session.team_uuids.begin() + i);
            found = true;
            break;
        }
    }

    if (!found) {
        client.send_reply(UNKNOWN_TEAM, "Not subscribed to this team");
        return;
    }
    client.send_reply(UNSUBSCRIBE_SUCCESS, client.session.uuid_str + "|" + team_uuid);
}
