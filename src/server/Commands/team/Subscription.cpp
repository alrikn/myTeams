/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** Subscription
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Environment.hpp"
#include "Map.hpp"
#include "Server.hpp"
#include <iostream>
#include <memory>
#include <string>

extern "C" {
    #include "../../../../libs/myteams/logging_server.h"
}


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
    for (const auto& t : client.session->teams) {
        if (t->get_uuid_str() == team_uuid) {
            client.send_reply(ALREADY_EXIST, "Already subscribed to this team");
            return;
        }
    }
    client.session->teams.push_back(team->second);
    //client.session->team_uuids.push_back(team_uuid);
    client.send_reply(SUBSCRIBE_SUCCESS, client.session->uuid_str + "|" + team_uuid);
    server_event_user_subscribed(client.session->uuid_str.c_str(), team_uuid.c_str());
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
    for (size_t i = 0; i < client.session->teams.size(); i++) {
        if (client.session->teams[i]->get_uuid_str() == team_uuid) {
            client.session->teams.erase(client.session->teams.begin() + i);
            //client.session->team_uuids.erase(client.session->team_uuids.begin() + i);
            found = true;
            break;
        }
    }

    if (!found) {
        client.send_reply(UNKNOWN_TEAM, team_uuid);
        return;
    }
    client.send_reply(UNSUBSCRIBE_SUCCESS, client.session->uuid_str + "|" + team_uuid);
    server_event_user_unsubscribed(team_uuid.c_str(), client.session->uuid_str.c_str());
}

void print_teams_subscribed(Connexion &client)
{
    for (const auto& team_ptr : client.session->teams) {
        if (!team_ptr)
            continue;
        std::string team_uuid = team_ptr->get_uuid_str();
        std::string team_name = team_ptr->get_name();
        std::string team_description = team_ptr->get_description();

        client.send_reply(SUBSCRIBED_TEAMS_DISPLAY, team_uuid + "|" + team_name + "|" + team_description);
    }
}

void print_users_subscribed(Server &server, const std::string& team_uuid, Connexion &client)
{
    auto team_it = server._teams_by_uuid.find(team_uuid);
    if (team_it == server._teams_by_uuid.end()) {
        client.send_reply(UNKNOWN_TEAM, team_uuid);
        return;
    }
    auto team_place = team_it->second;
    if (!team_place) {
        client.send_reply(UNKNOWN_TEAM, team_uuid);
        return;
    }
    //now we go look for every client to see if they are subscribed to this team
    //debug, print _users_by_uuid
    for (const auto& pair : server._users_by_uuid) {
        const std::shared_ptr<UserSession> user = pair.second;
        for (const auto& t : user->teams) {
            std::string t_uuid = t->get_uuid_str();
            if (t_uuid == team_uuid) {
                if (user->logged_in) {
                    client.send_reply(SUBSCRIBED_USERS_DISPLAY, user->uuid_str + "|" + user->username + "|1");
                } else {
                    client.send_reply(SUBSCRIBED_USERS_DISPLAY, user->uuid_str + "|" + user->username + "|0");
                }
                break;
            }
        }
    }
}

//subscribed has 2 implemntations
// /subscribed -> list all teams that the user is subscribed to
// /subscribed <team_uuid> -> list all users that are subscribed to the team
void handle_SUBSCRIBED(Server &server, Connexion &client, std::vector<std::string> &args)
{
    if (args.size() == 0) {
        print_teams_subscribed(client);
        return;
    }
    if (args.size() == 1) {
        print_users_subscribed(server, args[0], client);
        return;
    }
    client.send_reply(FAILURE, "SUBSCRIBED command takes either 0 or 1 argument");
}
