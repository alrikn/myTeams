/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** load_state
*/

#include "Server.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <unordered_set>
#include "json.hpp"

extern "C" {
    #include "../../../libs/myteams/logging_server.h"
}

namespace {
    constexpr const char *SAVE_FILE_NAME = "myteams_server_state.json";
    using json = nlohmann::json;

    std::string save_file_path()
    {
        return (std::filesystem::current_path() / SAVE_FILE_NAME).string();
    }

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

    void load_uuid(uuid_t &uuid, const std::string &uuid_str)
    {
        uuid_parse(uuid_str.c_str(), uuid);
    }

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

    Message deserialize_thread_message(const json &comment_json)
    {
        return Message(
            comment_json.value("body", std::string{}),
            comment_json.value("author_uuid", std::string{}),
            comment_json.value("timestamp", static_cast<time_t>(0))
        );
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
        std::cerr << "failed to parse save file: " << e.what() << std::endl;
        return;
    }

    _users_by_uuid.clear();
    _uuid_by_name.clear();
    _private_messages.clear();
    _teams_by_uuid.clear();
    _channels_by_uuid.clear();
    _threads_by_uuid.clear();
    std::unordered_set<std::string> seen_private_messages;

    if (root.contains("users") && root["users"].is_array()) {
        for (const auto &user_json : root["users"]) {
            UserSession user;

            user.uuid_str = user_json.value("uuid", std::string{});
            if (user.uuid_str.empty())
                continue;
            load_uuid(user.uuid, user.uuid_str);
            user.username = user_json.value("username", std::string{});
            user.team_uuids = read_string_array(user_json, "team_uuids");
            user.current_place = nullptr;
            user.logged_in = false;

            if (user_json.contains("private_messages") && user_json["private_messages"].is_array()) {
                for (const auto &conversation_json : user_json["private_messages"]) {
                    const std::string other_uuid = conversation_json.value("other_uuid", std::string{});

                    if (other_uuid.empty())
                        continue;

                    std::vector<PrivateMessage> messages;
                    if (conversation_json.contains("messages") && conversation_json["messages"].is_array()) {
                        for (const auto &message_json : conversation_json["messages"]) {
                            if (!message_json.is_object())
                                continue;
                            messages.push_back(deserialize_private_message(message_json));
                        }
                    }
                    user.private_messages[other_uuid] = messages;
                    for (const auto &message : messages) {
                        const std::string key = private_message_key(message);

                        if (seen_private_messages.insert(key).second)
                            _private_messages.push_back(message);
                    }
                }
            }

            _uuid_by_name[user.username] = user.uuid_str;
            _users_by_uuid[user.uuid_str] = user;
            server_event_user_loaded(user.uuid_str.c_str(), user.username.c_str());
        }
    }

    if (root.contains("teams") && root["teams"].is_array()) {
        for (const auto &team_json : root["teams"]) {
            const std::string team_uuid = team_json.value("uuid", std::string{});
            const std::string author_uuid = team_json.value("author_uuid", std::string{});
            const time_t timestamp = team_json.value("timestamp", static_cast<time_t>(0));

            if (team_uuid.empty())
                continue;

            auto team = std::make_shared<Team>(
                team_json.value("name", std::string{}),
                team_json.value("description", std::string{}),
                author_uuid,
                timestamp
            );

            team->set_uuid_str(team_uuid);
            for (const auto &channel_uuid : read_string_array(team_json, "channel_uuids"))
                team->append_uuid(channel_uuid);
            _teams_by_uuid[team_uuid] = team;
        }
    }

    std::unordered_map<std::string, std::string> channel_parent_by_uuid;
    if (root.contains("channels") && root["channels"].is_array()) {
        for (const auto &channel_json : root["channels"]) {
            const std::string channel_uuid = channel_json.value("uuid", std::string{});
            const std::string author_uuid = channel_json.value("author_uuid", std::string{});
            const time_t timestamp = channel_json.value("timestamp", static_cast<time_t>(0));
            const std::string parent_team_uuid = channel_json.value("parent_team_uuid", std::string{});

            if (channel_uuid.empty())
                continue;

            auto channel = std::make_shared<Channel>(
                channel_json.value("name", std::string{}),
                channel_json.value("description", std::string{}),
                author_uuid,
                timestamp
            );

            channel->set_uuid_str(channel_uuid);
            for (const auto &thread_uuid : read_string_array(channel_json, "thread_uuids"))
                channel->append_uuid(thread_uuid);
            _channels_by_uuid[channel_uuid] = channel;
            channel_parent_by_uuid[channel_uuid] = parent_team_uuid;
        }
    }

    std::unordered_map<std::string, std::string> thread_parent_by_uuid;
    if (root.contains("threads") && root["threads"].is_array()) {
        for (const auto &thread_json : root["threads"]) {
            const std::string thread_uuid = thread_json.value("uuid", std::string{});
            const std::string author_uuid = thread_json.value("author_uuid", std::string{});
            const time_t timestamp = thread_json.value("timestamp", static_cast<time_t>(0));
            const std::string parent_channel_uuid = thread_json.value("parent_channel_uuid", std::string{});

            if (thread_uuid.empty())
                continue;

            auto thread = std::make_shared<Thread>(
                thread_json.value("title", std::string{}),
                thread_json.value("message", std::string{}),
                author_uuid,
                timestamp
            );
            thread->set_uuid_str(thread_uuid);
            if (thread_json.contains("comments") && thread_json["comments"].is_array()) {
                for (const auto &comment_json : thread_json["comments"]) {
                    if (comment_json.is_object()) {
                        thread->append_message(deserialize_thread_message(comment_json));
                    } else if (comment_json.is_string()) {
                        thread->append_message(Message(
                            comment_json.get<std::string>(),
                            std::string{},
                            static_cast<time_t>(0)
                        ));
                    }
                }
            }

            _threads_by_uuid[thread_uuid] = thread;
            thread_parent_by_uuid[thread_uuid] = parent_channel_uuid;
        }
    }

    for (const auto &[channel_uuid, channel] : _channels_by_uuid) {
        (void)channel;
        for (const auto &[team_uuid, team] : _teams_by_uuid) {
            (void)team_uuid;
            for (const auto &team_channel_uuid : team->get_sub_uuids()) {
                if (team_channel_uuid == channel_uuid)
                    team->append_sub_places(_channels_by_uuid[channel_uuid]);
            }
        }
    }

    for (const auto &[channel_uuid, team_uuid] : channel_parent_by_uuid) {
        auto channel_it = _channels_by_uuid.find(channel_uuid);
        auto team_it = _teams_by_uuid.find(team_uuid);

        if (channel_it != _channels_by_uuid.end() && team_it != _teams_by_uuid.end())
            team_it->second->append_sub_places(channel_it->second);
    }

    for (const auto &[thread_uuid, thread] : _threads_by_uuid) {
        (void)thread;
        for (const auto &[channel_uuid, channel] : _channels_by_uuid) {
            (void)channel_uuid;
            for (const auto &channel_thread_uuid : channel->get_sub_uuids()) {
                if (channel_thread_uuid == thread_uuid)
                    channel->append_sub_places(_threads_by_uuid[thread_uuid]);
            }
        }
    }

    for (const auto &[thread_uuid, channel_uuid] : thread_parent_by_uuid) {
        auto thread_it = _threads_by_uuid.find(thread_uuid);
        auto channel_it = _channels_by_uuid.find(channel_uuid);

        if (thread_it != _threads_by_uuid.end() && channel_it != _channels_by_uuid.end())
            channel_it->second->append_sub_places(thread_it->second);
    }

    for (auto &[uuid, user] : _users_by_uuid) {
        (void)uuid;
        user.teams.clear();
        for (const auto &team_uuid : user.team_uuids) {
            auto team_it = _teams_by_uuid.find(team_uuid);
            if (team_it != _teams_by_uuid.end())
                user.teams.push_back(team_it->second);
        }
    }
}
