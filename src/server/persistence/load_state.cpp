/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** load_state
*/

#include "ClientManager.hpp"
#include "Server.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "json.hpp"

extern "C" {
    #include "../../../libs/myteams/logging_server.h"
}

namespace {
    constexpr const char *SAVE_FILE_NAME = "myteams_server_state.json";
    using json = nlohmann::json;

    // helper: where we read persisted server state from
    std::string save_file_path()
    {
        return (std::filesystem::current_path() / SAVE_FILE_NAME).string();
    }

    // helper: safely read an array of strings from json (or return empty)
    std::vector<std::string> read_string_array(const json &object, const char *key)
    {
        std::vector<std::string> values;

        if (!object.contains(key) || !object.at(key).is_array())
            return values;
        for (const auto &entry : object.at(key)) {
            if (entry.is_string())
                values.push_back(entry.get<std::string>());
        }
        return values;
    }

    // helper: parse uuid text into uuid_t storage used by UserSession
    void load_uuid(uuid_t &uuid, const std::string &uuid_str)
    {
        uuid_parse(uuid_str.c_str(), uuid);
    }

    // helper: decode one private message object from json
    PrivateMessage deserialize_private_message(const json &message_json)
    {
        PrivateMessage message;

        message.sender_uuid = message_json.value("sender_uuid", "");
        message.receiver_uuid = message_json.value("receiver_uuid", "");
        message.body = message_json.value("body", "");
        message.timestamp = message_json.value("timestamp", static_cast<time_t>(0));
        return message;
    }

    std::string private_message_key(const PrivateMessage &message)
    {
        return message.sender_uuid + "|" + message.receiver_uuid + "|" +
            std::to_string(message.timestamp) + "|" + message.body;
    }

    // helper: decode one thread comment object from json
    Message deserialize_thread_message(const json &comment_json)
    {
        return Message(
            comment_json.value("body", std::string{}),
            comment_json.value("author_uuid", std::string{}),
            comment_json.value("timestamp", static_cast<time_t>(0))
        );
    }
}

void Server::restore_teams(json &root)
{
    if (!root.contains("teams") || !root["teams"].is_array())
        return;

    for (const auto &team_json : root["teams"]) {
        const std::string team_uuid = team_json.value("uuid", std::string{});
        const std::string author_uuid = team_json.value("author_uuid", std::string{});
        const time_t timestamp = team_json.value("timestamp", static_cast<time_t>(0));
        const std::string name = team_json.value("name", std::string{});
        const std::string description = team_json.value("description", std::string{});
        const std::vector<std::string> channel_uuids = read_string_array(team_json, "channel_uuids"); //all the channels

        if (team_uuid.empty())
            continue;

        auto team = std::make_shared<Team>(
            name,
            description,
            author_uuid,
            timestamp
        );

        // restore id + child uuid refs (uuid refs are source of truth)
        team->set_uuid_str(team_uuid);
        team->set_timestamp(timestamp);
        for (const auto &channel_uuid : channel_uuids)
            team->append_uuid(channel_uuid);
        _teams_by_uuid[team_uuid] = team;
    }
}

void Server::restore_channels(json &root)
{
    if (!root.contains("channels") || !root["channels"].is_array())
        return;

    for (const auto &channel_json : root["channels"]) {
        const std::string channel_uuid = channel_json.value("uuid", std::string{});
        const std::string author_uuid = channel_json.value("author_uuid", std::string{});
        const time_t timestamp = channel_json.value("timestamp", static_cast<time_t>(0));
        const std::string name = channel_json.value("name", std::string{});
        const std::string description = channel_json.value("description", std::string{});
        const std::vector<std::string> thread_uuids = read_string_array(channel_json, "thread_uuids"); //all the threads

        if (channel_uuid.empty())
            continue;

        auto channel = std::make_shared<Channel>(
            name,
            description,
            author_uuid,
            timestamp
        );

        // restore id + child uuid refs only; runtime links come later
        channel->set_uuid_str(channel_uuid);
        channel->set_timestamp(timestamp);
        for (const auto &thread_uuid : thread_uuids)
            channel->append_uuid(thread_uuid);
        _channels_by_uuid[channel_uuid] = channel;
    }
}

void Server::restore_threads(json &root)
{
    if (!root.contains("threads") || !root["threads"].is_array())
        return;

    for (const auto &thread_json : root["threads"]) {
        const std::string thread_uuid = thread_json.value("uuid", std::string{});
        const std::string author_uuid = thread_json.value("author_uuid", std::string{});
        const time_t timestamp = thread_json.value("timestamp", static_cast<time_t>(0));
        const std::string name = thread_json.value("name", std::string{});
        const std::string description = thread_json.value("description", std::string{});
        const std::vector<std::string> comment_uuids = read_string_array(thread_json, "comment_uuids"); //all the comments

        if (thread_uuid.empty())
            continue;

        auto thread = std::make_shared<Thread>(
            name,
            description,
            author_uuid,
            timestamp
        );

        // restore id + child uuid refs only; runtime links come later
        thread->set_uuid_str(thread_uuid);
        thread->set_timestamp(timestamp);
        for (const auto &comment_uuid : comment_uuids)
            thread->append_uuid(comment_uuid);
        _threads_by_uuid[thread_uuid] = thread;

        //TODO: link the messages
    }
}

void Server::link_teams()
{
    for (auto &[uuid, team] : _teams_by_uuid) {
        for (const auto &channel_uuid : team->get_sub_uuids()) {
            if (_channels_by_uuid.count(channel_uuid)) {
                team->link_sub_place_runtime(_channels_by_uuid.at(channel_uuid));
            }
        }
    }
}

void Server::link_channels()
{
    for (auto &[uuid, channel] : _channels_by_uuid) {
        for (const auto &thread_uuid : channel->get_sub_uuids()) {
            if (_threads_by_uuid.count(thread_uuid)) {
                channel->link_sub_place_runtime(_threads_by_uuid.at(thread_uuid));
            }
        }
    }
}

void Server::restore_users(json &root)
{
    if (!root.contains("users") || !root["users"].is_array())
        return;

    for (const auto &user_json : root["users"]) {
        std::vector<std::string> team_uuids = read_string_array(user_json, "team_uuids"); //all the teams that the user belongs to
        std::string uuid_str = user_json.value("uuid", std::string{});
        std::string username = user_json.value("username", std::string{});
        auto private_messages_json = user_json.value("private_messages", json::array());
        if (uuid_str.empty() || username.empty())
            continue;
        std::shared_ptr<UserSession> user = std::make_shared<UserSession>();
        user->uuid_str = uuid_str;
        load_uuid(user->uuid, uuid_str);
        user->username = username;
        user->logged_in = false; //users are always loaded as logged out
        user->current_place = nullptr;
        user->teams = {};
        for (const auto &team_uuid : team_uuids) {
            if (_teams_by_uuid.count(team_uuid)) {
                user->teams.push_back(_teams_by_uuid.at(team_uuid));
            }
        }
        _users_by_uuid[uuid_str] = user;
        _uuid_by_name[username] = uuid_str;
        server_event_user_loaded(uuid_str.c_str(), username.c_str());

        //now for the hard part: the private messages.

        for (const auto &conversation_json : private_messages_json) {
            for (auto it = conversation_json.begin(); it != conversation_json.end(); it++) {
                std::string other_uuid = it.key();
                const json &messages_json = it.value();
                for (const auto &message_json : messages_json) {

                    PrivateMessage message = deserialize_private_message(message_json);
                    user->private_messages[other_uuid].push_back(message);
                }
            }
        }
    }
}


void Server::load_state()
{
    const std::filesystem::path path = save_file_path();

    if (!std::filesystem::exists(path))
        return;

    std::ifstream in(path);
    if (!in.is_open())
        return;

    json root;
    try {
        in >> root;
    } catch (const std::exception &e) {
        std::cout << "failed to parse save file: " << e.what() << std::endl;
        return;
    }

    // clear all registries before rebuild (full replace, not merge)
    _users_by_uuid.clear();
    _uuid_by_name.clear();
    _private_messages.clear();
    _teams_by_uuid.clear();
    _channels_by_uuid.clear();
    _threads_by_uuid.clear();

    //and now we rebuild everything

    restore_teams(root);
    restore_channels(root);
    restore_threads(root);

    link_teams();
    link_channels();


    restore_users(root);
}
