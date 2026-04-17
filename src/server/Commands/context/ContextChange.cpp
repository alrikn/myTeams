/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** ContextChange
*/

#include "ClientManager.hpp"
#include "Map.hpp"
#include "Server.hpp"
#include "Command.hpp"
#include "Environment.hpp"
#include <algorithm>

bool change_to_team_context(Connexion *client, Server *server, const std::string& team_uuid)
{
    //check if the team exists
    auto team_it = server->_teams_by_uuid.find(team_uuid);

    if (team_it == server->_teams_by_uuid.end()) {
        client->send_reply(UNKNOWN_TEAM, "Team does not exist.");
        return false;
    }
    //check if the user is part of the team
    bool is_member = false;
    for (const auto& team : client->session->teams) {
        if (team->get_uuid_str() == team_uuid) {
            is_member = true;
            break;
        }
    }
    if (!is_member) {
        client->send_reply(FAILURE, "You are not a member of this team.");
        return false;
    }
    std::shared_ptr<IPlace> team = team_it->second;
    client->session->current_place = team;
    client->send_reply(USE_SUCCESS, "Context changed to team: " + client->session->current_place->get_name());
    return true;
}

bool change_context_to_child(Connexion* client, const std::string& uuid, const std::string& type_name) {
    std::vector<std::shared_ptr<IPlace>> sub_places = client->session->current_place->get_sub_places();


    for (const auto& sub_place : sub_places) {
        if (sub_place->get_uuid_str() == uuid) {
            client->session->current_place = sub_place;
            client->send_reply(USE_SUCCESS, "Context changed to " + type_name + ": " + client->session->current_place->get_name());
            return true;
        }
    }

    int error_code = FAILURE;
    if (client->session->current_place->get_type() == TYPE::TEAM)
        error_code = UNKNOWN_CHANNEL;
    else if (client->session->current_place->get_type() == TYPE::CHANNEL)
        error_code = UNKNOWN_THREAD;
    client->send_reply(error_code, uuid);
    return false;



}

void handle_USE(Server &server, Connexion &client, std::vector<std::string>& args)
{

    if (args.empty()) {
        client.session->current_place = nullptr;
        client.send_reply(USE_SUCCESS, "Context reset to root.");
        return;
    }
    //now for the complex part. the users can have between 1 and 3 arguments, and based on the number of arguments we will change the context to the corresponding place.
    // also we need to check that the user is actually part of the team/channel/thread that they are trying to access
    //if they are in a team context, we can assume that there should be at least 2 arguments (channel and thread) (but could be only 1 if they just want to access a channel)
    //if they are in a channel context, we can assume that there can only be 1 argument (thread)

    if (args.size() > 3) {
        client.send_reply(INVALID_ARGUMENTS, "Too many arguments for USE command.");
        return;
    }


    size_t i = 0;
    for (size_t i = 0; i < args.size(); i++) {
        // TEAM
        if (!client.session->current_place) {
            if (!change_to_team_context(&client, &server, args[i]))
                return;
            continue;
        }

        // CHANNEL
        if (i < args.size() &&
            client.session->current_place->get_type() == TYPE::TEAM) {
            if (!change_context_to_child(&client, args[i], "channel"))
                return;
            continue;
        }

        // THREAD
        if (i < args.size() &&
            client.session->current_place->get_type() == TYPE::CHANNEL) {
            if (!change_context_to_child(&client, args[i], "thread"))
                return;
            continue;
        }
    }
}
