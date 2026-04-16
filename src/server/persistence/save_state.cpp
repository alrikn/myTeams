/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** save_state
*/

#include "Server.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include "json.hpp"

namespace {
    constexpr const char *SAVE_FILE_NAME = "myteams_server_state.json";
    using json = nlohmann::json;

    std::string save_file_path()
    {
        return (std::filesystem::current_path() / SAVE_FILE_NAME).string();
    }

    json serialize_private_message(const PrivateMessage &message)
    {
        return json{
            {"sender_uuid", message.sender_uuid},
            {"receiver_uuid", message.receiver_uuid},
            {"body", message.body},
            {"timestamp", message.timestamp}
        };
    }

    json serialize_thread_message(const Message &message)
    {
        return json{
            {"body", message.body},
            {"author_uuid", message.author_uuid},
            {"timestamp", message.timestamp}
        };
    }
}

json Server::save_thread(json &root, std::shared_ptr<Thread> thread)
{
    json thread_json;

    thread_json["uuid"] = thread->get_uuid_str();
    thread_json["title"] = thread->get_name();
    thread_json["message"] = thread->get_description();
    thread_json["author_uuid"] = thread->get_author_uuid();
    thread_json["timestamp"] = thread->get_timestamp();
    thread_json["comments"] = json::array();
    for (const auto &comment : thread->get_messages())
        thread_json["comments"].push_back(serialize_thread_message(comment));
    root["threads"].push_back(thread_json);
    return root;
}

json Server::save_channel(json &root, std::shared_ptr<Channel> channel)
{
    json channel_json;

    channel_json["uuid"] = channel->get_uuid_str();
    channel_json["name"] = channel->get_name();
    channel_json["description"] = channel->get_description();
    channel_json["author_uuid"] = channel->get_author_uuid();
    channel_json["timestamp"] = channel->get_timestamp();
    channel_json["thread_uuids"] = channel->get_sub_uuids();
    root["channels"].push_back(channel_json);

    for (const auto &thread_uuid : channel->get_sub_uuids()) {
        if (_threads_by_uuid.count(thread_uuid)) {
            save_thread(root, _threads_by_uuid.at(thread_uuid));
        }
    }
    return root;
}

json Server::save_team(json &root, std::shared_ptr<Team> team)
{
    json team_json;

    team_json["uuid"] = team->get_uuid_str();
    team_json["name"] = team->get_name();
    team_json["description"] = team->get_description();
    team_json["author_uuid"] = team->get_author_uuid();
    team_json["timestamp"] = team->get_timestamp();
    team_json["channel_uuids"] = team->get_sub_uuids();
    root["teams"].push_back(team_json);


    for (const auto &channel_uuid : team->get_sub_uuids()) {
        if (_channels_by_uuid.count(channel_uuid)) {
            save_channel(root, _channels_by_uuid.at(channel_uuid));
        }
    }
    return root;
}

json Server::save_user_session(json &root, const std::shared_ptr<UserSession> &session)
{
    json user_json;
    user_json["uuid"] = session->uuid_str;
    user_json["username"] = session->username;
    user_json["team_uuids"] = json::array();
    user_json["private_messages"] = json::array();

    std::vector<std::string> team_uuids;
    for (const auto &team_ptr : session->teams) {
        if (!team_ptr)            continue;
        team_uuids.push_back(team_ptr->get_uuid_str());
    }
    user_json["team_uuids"] = team_uuids;

    for (const auto &[other_uuid, messages] : session->private_messages) {
        json conversation;

        conversation[other_uuid] = json::array(); //so we can keep track of who is talking to who

        for (const auto &message : messages)
            conversation[other_uuid].push_back(serialize_private_message(message));
        user_json["private_messages"].push_back(conversation);
    }

    root["users"].push_back(user_json);
    return root;
}

void Server::save_state()
{
    json root;
    //we will first define the structure
    root["users"] = json::array();
    root["teams"] = json::array();
    root["channels"] = json::array();
    root["threads"] = json::array();
    //root["private_messages"] = json::array();
    root["thread_messages"] = json::array();

    //now we move on to filling the structure
    for (const auto &[uuid, team_ptr] : _teams_by_uuid) {
        root = save_team(root, team_ptr);
    }
    //now we save the users.
    for (const auto &[uuid, user] : _users_by_uuid) {
        root = save_user_session(root, user);
    }

    //TODO: delete this unholy mess
    /*
    for (const auto &[uuid, user] : _users_by_uuid) {
        json user_json;

        user_json["uuid"] = uuid;
        user_json["username"] = user.username;
        std::vector<std::string> team_uuids;
        for (const auto &team_ptr : user.teams) {
            if (!team_ptr)
                continue;
            team_uuids.push_back(team_ptr->get_uuid_str());
        }
        user_json["team_uuids"] = team_uuids;

        user_json["private_messages"] = json::array();
        for (const auto &[other_uuid, messages] : user.private_messages) {
            json conversation;

            conversation["other_uuid"] = other_uuid;
            conversation["messages"] = json::array();
            for (const auto &message : messages)
                conversation["messages"].push_back(serialize_private_message(message));
            user_json["private_messages"].push_back(conversation);
        }

        root["users"].push_back(user_json);
    }

    root["teams"] = json::array();
    for (const auto &[uuid, team_ptr] : _teams_by_uuid) {
        const Team &team = *team_ptr;
        json team_json;

        team_json["uuid"] = uuid;
        team_json["name"] = team.get_name();
        team_json["description"] = team.get_description();
        team_json["author_uuid"] = team.get_author_uuid();
        team_json["timestamp"] = team.get_timestamp();
        team_json["channel_uuids"] = team.get_sub_uuids();
        root["teams"].push_back(team_json);
    }

    std::unordered_map<std::string, std::string> channel_parent_by_uuid;
    for (const auto &[team_uuid, team_ptr] : _teams_by_uuid) {
        for (const auto &channel_uuid : team_ptr->get_sub_uuids())
            channel_parent_by_uuid[channel_uuid] = team_uuid;
    }

    root["channels"] = json::array();
    for (const auto &[uuid, channel_ptr] : _channels_by_uuid) {
        const Channel &channel = *channel_ptr;
        json channel_json;

        channel_json["uuid"] = uuid;
        channel_json["name"] = channel.get_name();
        channel_json["description"] = channel.get_description();
        channel_json["author_uuid"] = channel.get_author_uuid();
        channel_json["timestamp"] = channel.get_timestamp();
        channel_json["parent_team_uuid"] = channel_parent_by_uuid.count(uuid) ? channel_parent_by_uuid.at(uuid) : "";
        channel_json["thread_uuids"] = channel.get_sub_uuids();
        root["channels"].push_back(channel_json);
    }

    std::unordered_map<std::string, std::string> thread_parent_by_uuid;
    for (const auto &[channel_uuid, channel_ptr] : _channels_by_uuid) {
        for (const auto &thread_uuid : channel_ptr->get_sub_uuids())
            thread_parent_by_uuid[thread_uuid] = channel_uuid;
    }

    root["threads"] = json::array();
    for (const auto &[uuid, thread_ptr] : _threads_by_uuid) {
        const Thread &thread = *thread_ptr;
        json thread_json;

        thread_json["uuid"] = uuid;
        thread_json["title"] = thread.get_name();
        thread_json["message"] = thread.get_description();
        thread_json["author_uuid"] = thread.get_author_uuid();
        thread_json["timestamp"] = thread.get_timestamp();
        thread_json["parent_channel_uuid"] = thread_parent_by_uuid.count(uuid) ? thread_parent_by_uuid.at(uuid) : "";
        thread_json["comments"] = json::array();
        for (const auto &comment : thread.get_messages())
            thread_json["comments"].push_back(serialize_thread_message(comment));
        root["threads"].push_back(thread_json);
    }
    */

    const std::string tmp_path = save_file_path() + ".tmp";
    std::ofstream out(tmp_path, std::ios::trunc);

    if (!out.is_open()) {
        std::cerr << "failed to open save file for writing: " << tmp_path << std::endl;
        return;
    }

    out << root.dump(2);
    out.close();

    std::error_code ec;
    std::filesystem::rename(tmp_path, save_file_path(), ec);
    if (ec) {
        std::filesystem::remove(save_file_path(), ec);
        ec.clear();
        std::filesystem::rename(tmp_path, save_file_path(), ec);
    }

    if (ec) {
        std::cerr << "failed to finalize save file: " << ec.message() << std::endl;
        std::filesystem::remove(tmp_path, ec);
    }
}
