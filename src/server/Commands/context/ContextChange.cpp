/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** ContextChange
*/

#include "ClientManager.hpp"
#include "Server.hpp"
#include "Command.hpp"
#include "Environment.hpp"
#include <algorithm>

bool change_to_team_context(Connexion *client, Server *server, const std::string& team_uuid)
{
    //check if the team exists
    auto team_it = server->_teams_by_uuid.find(team_uuid);

    if (team_it == server->_teams_by_uuid.end()) {
        client->send_reply(client->control_fd, 404, "Team does not exist.");
        return false;
    }
    //check if the user is part of the team
    bool is_member = false;
    for (const auto& team : client->session.teams) {
        if (team->get_uuid_str() == team_uuid) {
            is_member = true;
            break;
        }
    }
    if (!is_member) {
        client->send_reply(client->control_fd, 403, "You are not a member of this team.");
        return false;
    }
    std::shared_ptr<IPlace> team = team_it->second;
    client->session.current_place = team;
    client->send_reply(client->control_fd, 200, "Context changed to team: " + client->session.current_place->get_name());
    return true;
}

bool change_context_to_child( Connexion* client, const std::string& uuid, const std::string& uuid_str) {
    auto sub_places = client->session.current_place->get_sub_places();

    auto it = std::find_if(sub_places.begin(), sub_places.end(),
        [&](const auto& p) {
            return p->get_uuid_str() == uuid;
        });

    if (it == sub_places.end()) {
        client->send_reply(client->control_fd, 404,
            uuid_str + " does not exist in current context.");
        return false;
    }

    client->session.current_place = *it;
    client->send_reply(client->control_fd, 200, "Context changed to " + uuid_str + ": " + client->session.current_place->get_name());

    return true;
}

void Command::handle_USE()
{
    //Sets the command context to a team/channel/thread
    std::vector<std::string> args;
    std::istringstream iss(arg);
    std::string word;

    while (iss >> word) {
        args.push_back(word);
    }
    if (argc == 0) {
        client->session.current_place = nullptr;
        client->send_reply(client->control_fd, 200, "Context reset to root.");
        return;
    }
    //now for the complex part. the users can have between 1 and 3 arguments, and based on the number of arguments we will change the context to the corresponding place.
    // also we need to check that the user is actually part of the team/channel/thread that they are trying to access
    //if they are in a team context, we can assume that there should be at least 2 arguments (channel and thread) (but could be only 1 if they just want to access a channel)
    //if they are in a channel context, we can assume that there can only be 1 argument (thread)

    if (argc > 3) {
        client->send_reply(client->control_fd, 400, "Too many arguments for USE command.");
        return;
    }


    size_t i = 0;

    // TEAM
    if (!client->session.current_place) {
        if (!change_to_team_context(client, server, args[i++]))
            return;
    }

    // CHANNEL
    if (i < args.size() &&
        client->session.current_place->get_type() == TYPE::TEAM) {
        if (!change_context_to_child(client, args[i++], "channel"))
            return;
    }

    // THREAD
    if (i < args.size() &&
        client->session.current_place->get_type() == TYPE::CHANNEL) {
        if (!change_context_to_child(client, args[i++], "thread"))
            return;
    }
}
