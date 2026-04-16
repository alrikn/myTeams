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


    //TODO: delete this unholy mess
    /*
    // convos are mirrored in both users's maps: keep 1copy in global history
    std::unordered_set<std::string> seen_private_messages;
    
    std::unordered_map<std::string, std::vector<std::string>> user_team_uuids; //temp storage for persisted team memberships until we can rebuild runtime links after all teams are loaded

    // 1: restore users and private convos
    if (root.contains("users") && root["users"].is_array()) {
        for (const auto &user_json : root["users"]) {
            UserSession user;

            // identity fields are mandatory for a valid user entry
            user.uuid_str = user_json.value("uuid", std::string{});
            if (user.uuid_str.empty())
                continue;
            load_uuid(user.uuid, user.uuid_str);
            user.username = user_json.value("username", std::string{});
            user_team_uuids[user.uuid_str] = read_string_array(user_json, "team_uuids"); //all the teams that the user belongs to

            user.current_place = nullptr;
            user.logged_in = false;

            // nested private conversations keyed by "other user uuid"
            if (user_json.contains("private_messages") && user_json["private_messages"].is_array()) {
                for (const auto &conversation_json : user_json["private_messages"]) {
                    const std::string other_uuid = conversation_json.value("other_uuid", std::string{});

                    if (other_uuid.empty())
                        continue;

                    std::vector<PrivateMessage> messages;
                    if (conversation_json.contains("messages") && conversation_json["messages"].is_array()) {
                        for (const auto &message_json : conversation_json["messages"]) {
                            // skip malformed message entries silently
                            if (!message_json.is_object())
                                continue;
                            messages.push_back(deserialize_private_message(message_json));
                        }
                    }

                    // keep per user convos map exactly as saved
                    user.private_messages[other_uuid] = messages;

                    // also rebuild global priv msg list once (deduped across mirrored conversations)
                    for (const auto &message : messages) {
                        const std::string key = private_message_key(message);

                        if (seen_private_messages.insert(key).second)
                            _private_messages.push_back(message);
                    }
                }
            }

            // rebuild both indexes used by command handlers
            _uuid_by_name[user.username] = user.uuid_str;
            _users_by_uuid[user.uuid_str] = user;
            server_event_user_loaded(user.uuid_str.c_str(), user.username.c_str());
        }
    }

    // 2: restore teams with persisted child uuid references only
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

            // restore id + child uuid refs (uuid refs are source of truth)
            team->set_uuid_str(team_uuid);
            for (const auto &channel_uuid : read_string_array(team_json, "channel_uuids"))
                team->append_uuid(channel_uuid);
            _teams_by_uuid[team_uuid] = team;
        }
    }

    // parent map used for one linking pass after all objects exist
    std::unordered_map<std::string, std::string> channel_parent_by_uuid;

    // 3: restore channels with persisted child uuid references only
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

            // restore id + child uuid refs only; runtime links come later
            channel->set_uuid_str(channel_uuid);
            for (const auto &thread_uuid : read_string_array(channel_json, "thread_uuids"))
                channel->append_uuid(thread_uuid);
            _channels_by_uuid[channel_uuid] = channel;
            channel_parent_by_uuid[channel_uuid] = parent_team_uuid;
        }
    }

    // like before
    std::unordered_map<std::string, std::string> thread_parent_by_uuid;

    // 4: restore threads and comments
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

            // restore thread identity
            thread->set_uuid_str(thread_uuid);

            // support both new structured comments and old string key used to dedupe mirrored priv msgs recordsonly comments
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

    // 5: rebuild runtime parent->child pointers
    // source of truth for uuid relationships is the persisted *_uuids arrays loaded above
    for (const auto &[channel_uuid, team_uuid] : channel_parent_by_uuid) {
        auto channel_it = _channels_by_uuid.find(channel_uuid);
        auto team_it = _teams_by_uuid.find(team_uuid);

        if (channel_it != _channels_by_uuid.end() && team_it != _teams_by_uuid.end()) {
            auto team_place = std::dynamic_pointer_cast<APlace>(team_it->second);

            // runtime link only -> does not reappend uuid refs
            if (team_place)
                team_place->link_sub_place_runtime(channel_it->second);
        }
    }

    for (const auto &[thread_uuid, channel_uuid] : thread_parent_by_uuid) {
        auto thread_it = _threads_by_uuid.find(thread_uuid);
        auto channel_it = _channels_by_uuid.find(channel_uuid);

        if (thread_it != _threads_by_uuid.end() && channel_it != _channels_by_uuid.end()) {
            auto channel_place = std::dynamic_pointer_cast<APlace>(channel_it->second);

            // runtime link only -> does not reappend uuid refs
            if (channel_place)
                channel_place->link_sub_place_runtime(thread_it->second);
        }
    }

    // 6: rebuild user's runtime team pointers from persisted team uuids
    for (auto &[uuid, user] : _users_by_uuid) {
        (void)uuid;

        // runtime convenience vector rebuilt from persisted memberships
        user.teams.clear();
        if (user_team_uuids.find(user.uuid_str) != user_team_uuids.end()) {
            for (auto &team_uuid : user_team_uuids.at(user.uuid_str)) {
                auto team_it = _teams_by_uuid.find(team_uuid);
                if (team_it != _teams_by_uuid.end())
                    user.teams.push_back(team_it->second);
            }
        }
    }
    */
}
