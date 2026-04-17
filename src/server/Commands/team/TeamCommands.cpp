/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** TeamCommands
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Environment.hpp"
#include "Map.hpp"
#include "Server.hpp"
#include "ServerEvents.hpp"
#include "base_64.hpp"

extern "C" {
    #include "../../../../libs/myteams/logging_server.h"
}

void create_team(Server &server, Connexion &client, std::vector<std::string>& args)
{
    std::string team_name = args[0];
    std::string team_description = args[1];

    if (team_name.empty() || team_description.empty()) {
        client.send_reply(INVALID_ARGUMENTS, "Team name and description cannot be empty.");
        return;
    }
    //check if a team with the same name already exists
    for (const auto& pair : server._teams_by_uuid) {
        if (pair.second->get_name() == team_name) {
            client.send_reply(ALREADY_EXIST, "A team with this name already exists.");
            return;
        }
    }

    //now we add the team to the server list of teams and to teh user who made the team

    auto team = std::make_shared<Team>(team_name, team_description, client.session->uuid_str, std::time(nullptr));
    server._teams_by_uuid[team->get_uuid_str()] = team;

    //on creation, user should not immediately be part of a team.
    //client.session->teams.push_back(team);

    //debug
    //printf("Team created with name: %s, description: %s, uuid: %s\n", team_name.c_str(), team_description.c_str(), team->get_uuid_str().c_str());
    server_event_team_created(team->get_uuid_str().c_str(), team_name.c_str(), client.session->uuid_str.c_str());
    client.send_reply( TEAM_CREATED, team->get_uuid_str() + "|" + team_name + "|" + team_description);
    dispatch_team_created_event(
        server,
        client.session->uuid_str,
        team->get_uuid_str(),
        team_name,
        team_description);
}

void create_child(Server &server, Connexion &client, std::vector<std::string>& args, const IPlace& parent_class)
{
    std::string name = args[0];
    std::string description = args[1];
    std::time_t creation_time = std::time(nullptr);

    if (name.empty() || description.empty()) {
        client.send_reply(INVALID_ARGUMENTS, "Name and description cannot be empty.");
        return;
    }
    TYPE parent_type = parent_class.get_type();

    std::shared_ptr<IPlace> new_place;

    switch (parent_type) {
        case TYPE::TEAM:
            new_place = std::make_shared<Channel>(name, description, client.session->uuid_str, creation_time);
            server_event_channel_created(client.session->current_place->get_uuid_str().c_str(), new_place->get_uuid_str().c_str(), name.c_str());

            break;
        case TYPE::CHANNEL:
            new_place = std::make_shared<Thread>(name, description, client.session->uuid_str, creation_time);
            server_event_thread_created(parent_class.get_uuid_str().c_str(), new_place->get_uuid_str().c_str(), client.session->uuid_str.c_str(), name.c_str(), description.c_str());
            //server_event_thread_created(new_place->get_uuid_str().c_str(), new_place->get_uuid_str().c_str(), name.c_str());
            break;
        default:
            client.send_reply(FAILURE, "You cannot create a resource in the current context.");
            return;
    }

    client.session->current_place->append_sub_places(new_place);

    //now we add things to the server
    if (parent_type == TYPE::TEAM) {
        server._channels_by_uuid[new_place->get_uuid_str()] = std::static_pointer_cast<Channel>(new_place);
    } else if (parent_type == TYPE::CHANNEL) {
        server._threads_by_uuid[new_place->get_uuid_str()] = std::static_pointer_cast<Thread>(new_place);
    }

    //debug
    //printf("Created %s with name: %s, description: %s\n", parent_type == TYPE::TEAM ? "channel" : "thread", name.c_str(), description.c_str());
    //todo make timestamp a real thing inside the thread
    if (parent_type == TYPE::TEAM) {
        client.send_reply(CHANNEL_CREATED,
            new_place->get_uuid_str() + "|" + name + "|" + description);
        dispatch_channel_created_event(
            server,
            parent_class.get_uuid_str(),
            new_place->get_uuid_str(),
            name,
            description);
    } else {
        client.send_reply(THREAD_CREATED,
            new_place->get_uuid_str() + "|" + client.session->uuid_str + "|"
            + std::to_string(creation_time) + "|" + name + "|" + description);
        dispatch_thread_created_event(
            server,
            parent_class.get_uuid_str(),
            new_place->get_uuid_str(),
            client.session->uuid_str,
            creation_time,
            name,
            description);
    }
}

void create_message(Server &server, Connexion &client, std::vector<std::string>& args)
{
    std::string encoded_body;
    for (const auto& arg : args) {
        if (!encoded_body.empty())
            encoded_body += " ";
        encoded_body += arg;
    }
    //TODO: make sure its valid base64
    //auto decoded_vector = base64_decode(encoded_body);
    //std::string message_body(decoded_vector.begin(), decoded_vector.end());
    std::string message_body = encoded_body; //for now we just use the encoded body as the message body, until we implement the base64 decoding
    if (message_body.empty()) {
        client.send_reply(INVALID_ARGUMENTS, "Message body cannot be empty.");
        return;
    }
    auto new_message = Message(message_body, client.session->uuid_str, std::time(nullptr));
    client.session->current_place->append_message(new_message);
    //todo put time as a real things inside the message
    client.send_reply(REPLY_CREATED,
        client.session->current_place->get_uuid_str() + "|"
        + new_message.author_uuid + "|"
        + std::to_string(new_message.timestamp) + "|"
        + message_body);
    dispatch_thread_reply_event(
        server,
        client.session->current_place->get_uuid_str(),
        new_message.author_uuid,
        message_body);
    server_event_reply_created(client.session->current_place->get_uuid_str().c_str(), new_message.author_uuid.c_str(), message_body.c_str());
}

void handle_CREATE(Server &server, Connexion &client, std::vector<std::string>& args)
{
    //based on the context, create the sub resource
    if (!client.session->current_place && args.size() == 2) {
        //we create a team
        create_team(server, client, args);
        return;
    }
    TYPE current_type = client.session->current_place->get_type();
    if ((current_type == TYPE::TEAM || current_type == TYPE::CHANNEL) && args.size() == 2) {
        create_child(server, client, args, *client.session->current_place);
        return;
    }
    if (current_type == TYPE::THREAD && args.size() >= 1) {
        create_message(server, client, args);
        return;
    }
    client.send_reply(INVALID_ARGUMENTS, "Invalid number of arguments for CREATE command.");
}
