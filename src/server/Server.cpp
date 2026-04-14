/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Server
*/

#include "Server.hpp"
#include "ClientManager.hpp"
#include <cerrno>
#include <cstdlib>
#include <csignal>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <unistd.h>
#include "Command.hpp"
#include "Parser.hpp"
#include "json.hpp"

extern "C" {
    #include "../../libs/myteams/logging_server.h"
}

extern volatile sig_atomic_t g_shutdown_requested;

namespace {
    constexpr const char *SAVE_FILE_NAME = "myteams_server_state.json"; // using constexpr insted of char *name bc its safer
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

    json serialize_private_message(const PrivateMessage &message)
    {
        return json{
            {"sender_uuid", message.sender_uuid},
            {"receiver_uuid", message.receiver_uuid},
            {"body", message.body},
            {"timestamp", message.timestamp}
        };
    }

    PrivateMessage deserialize_private_message(const json &object)
    {
        PrivateMessage message;

        message.sender_uuid = object.value("sender_uuid", std::string{});
        message.receiver_uuid = object.value("receiver_uuid", std::string{});
        message.body = object.value("body", std::string{});
        message.timestamp = object.value("timestamp", 0);
        return message;
    }
}


Server::Server(int port)
{
    _port = port;
    std::cout << "port = " << _port  << std::endl;

    _server_fd = set_up_server_socket(_port);
    add_fd(_fds, _server_fd);

    // load the last known state before accepting clients so the runtime starts updated
    load_state();
}

Server::~Server()
{
    // persist first: the whole point of shutdown is to preserve the in memory model
    save_state();

    // then let the current connection objects clean up their file descriptors
    _clients.clear();

    if (_server_fd >= 0)
        close(_server_fd);
}

void Server::sync_active_sessions_to_registry()
{
    for (auto &[fd, client] : _clients) {
        (void)fd;
        if (!client.logged_in || client.session.uuid_str.empty())
            continue;

        UserSession *registry_user = find_user_by_uuid(client.session.uuid_str);
        if (!registry_user)
            continue;

        // keep persistent user data in sync with what the live connection changed
        registry_user->username = client.session.username;
        registry_user->team_uuids = client.session.team_uuids;
        if (registry_user->team_uuids.empty()) {
            for (const auto &team_ptr : client.session.teams) {
                if (team_ptr)
                    registry_user->team_uuids.push_back(team_ptr->get_uuid_str());
            } // in case the uuids do not exits it rebuild them from the runtime team pointer
        }
        registry_user->teams = client.session.teams;
        registry_user->private_messages = client.session.private_messages;
        registry_user->logged_in = true;
    }
}

void Server::remove_client(int client_fd)
{
    auto client_it = _clients.find(client_fd);
    if (client_it != _clients.end() && client_it->second.logged_in) {
        UserSession *session = find_user_by_uuid(client_it->second.session.uuid_str);
        if (session) {
            session->username = client_it->second.session.username;
            session->team_uuids = client_it->second.session.team_uuids;
            if (session->team_uuids.empty()) {
                for (const auto &team_ptr : client_it->second.session.teams) {
                    if (team_ptr)
                        session->team_uuids.push_back(team_ptr->get_uuid_str());
                }
            }
            session->teams = client_it->second.session.teams;
            session->private_messages = client_it->second.session.private_messages;
            session->logged_in = false;
        }
    }

    _clients.erase(client_fd);

    for (size_t i = 0; i < _fds.size(); ++i) {
        if (_fds[i].fd == client_fd) {
            _fds.erase(_fds.begin() + i);
            break;
        }
    }
}

void Server::accept_new_client()
{
    //Connexion new_client;

    //whats going on:
    //Takes the first waiting client from the queue
    //Creates a new socket dedicated to that client
    //Returns a new file descriptor
    sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    //accept removes the request(client) from the queue
    //and a new socket is created, and from all this we got a  new file descriptor
    int client_fd = accept(_server_fd, (struct sockaddr*)&client_addr, &client_len);

    add_fd(_fds, client_fd);
    //we should probably add more stuff inside the client
    //new_client.control_fd = client_fd;
    _clients[client_fd].control_fd = client_fd;
    //_clients[client_fd].ftp_root = _root;
    //std::cout << "_clients[client_fd].cwd = " << _clients[client_fd].cwd << std::endl;
    _clients[client_fd].send_reply(client_fd, 220, "Service ready for new user.");
}

void Server::handle_client_event(int client_fd)
{
    Connexion &client = _clients.at(client_fd);
    char buf[4096];
    ssize_t n = read(client_fd, buf, sizeof(buf));
    size_t pos;

    if (n <= 0) { //client disc
        remove_client(client_fd);
        return;
    }

    client.cmd_buffer.append(buf, n);
    pos = client.cmd_buffer.find("\r\n"); //this is CRLF
    while ((pos) != std::string::npos) { //while loop cus they can be sending multiple commands at same time
        std::string line = client.cmd_buffer.substr(0, pos);
        client.cmd_buffer.erase(0, pos + 2);
        _command.execute_command(*this, client, line); //this is where the magic happens
        pos = client.cmd_buffer.find("\r\n");
    }
}

void Server::handle_event()
{
    for (size_t i = 0; i < _fds.size(); ++i) {
        if (!(_fds[i].revents & POLLIN)) //check if an event happened that we can read
            continue;

        if (_fds[i].fd == _server_fd) { //this means that there is a new client we need to acces
            accept_new_client();
        } else {//otherwise it means that the client sent us smth, so we read it
            handle_client_event(_fds[i].fd);
        }
    }
}

/*
- we have a main poll loop that monitors server socket + all client contol socket

*/
void Server::run()
{
    while (!g_shutdown_requested) {
        //-1 will mean that we only unblock when there is smth that we have received
        if (poll(_fds.data(), _fds.size(), -1) < 0) {
            if (errno == EINTR && g_shutdown_requested)
                break;
            perror("poll");
            break;
        }

        handle_event();
    }
}

void Server::save_state()
{
    sync_active_sessions_to_registry();

    json root;

    root["users"] = json::array();
    for (const auto &[uuid, user] : _users_by_uuid) {
        json user_json;

        user_json["uuid"] = uuid;
        user_json["username"] = user.username;
        user_json["team_uuids"] = user.team_uuids;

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
        thread_json["parent_channel_uuid"] = thread_parent_by_uuid.count(uuid) ? thread_parent_by_uuid.at(uuid) : "";
        thread_json["comments"] = thread.get_messages();
        root["threads"].push_back(thread_json);
    }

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
    } catch (const std::exception &error) {
        std::cerr << "failed to parse save file: " << error.what() << std::endl;
        return;
    }

    _users_by_uuid.clear();
    _uuid_by_name.clear();
    _private_messages.clear();
    _teams_by_uuid.clear();
    _channels_by_uuid.clear();
    _threads_by_uuid.clear();

    if (root.contains("users") && root["users"].is_array()) {
        for (const auto &user_json : root["users"]) {
            UserSession user;

            user.uuid_str = user_json.value("uuid", std::string{});
            if (user.uuid_str.empty())
                continue;
            load_uuid(user.uuid, user.uuid_str);
            user.username = user_json.value("username", std::string{});
            user.team_uuids = read_string_array(user_json, "team_uuids");
            user.logged_in = false;

            if (user_json.contains("private_messages") && user_json["private_messages"].is_array()) {
                for (const auto &conversation : user_json["private_messages"]) {
                    const std::string other_uuid = conversation.value("other_uuid", std::string{});
                    if (other_uuid.empty())
                        continue;

                    std::vector<PrivateMessage> messages;
                    if (conversation.contains("messages") && conversation["messages"].is_array()) {
                        for (const auto &message_json : conversation["messages"])
                            messages.push_back(deserialize_private_message(message_json));
                    }
                    user.private_messages[other_uuid] = messages;
                    for (const auto &message : messages)
                        _private_messages.push_back(message);
                }
            }

            _uuid_by_name[user.username] = user.uuid_str;
            _users_by_uuid[user.uuid_str] = user;
            server_event_user_loaded(user.uuid_str.c_str(), user.username.c_str());
        }
    }

    if (root.contains("teams") && root["teams"].is_array()) {
        for (const auto &team_json : root["teams"]) {
            auto team = std::make_shared<Team>(
                team_json.value("name", std::string{}),
                team_json.value("description", std::string{})
            );

            const std::string team_uuid = team_json.value("uuid", std::string{});
            if (team_uuid.empty())
                continue;
            team->set_uuid_str(team_uuid);
            for (const auto &channel_uuid : read_string_array(team_json, "channel_uuids"))
                team->append_uuid(channel_uuid);
            _teams_by_uuid[team_uuid] = team;
        }
    }

    if (root.contains("channels") && root["channels"].is_array()) {
        for (const auto &channel_json : root["channels"]) {
            auto channel = std::make_shared<Channel>(
                channel_json.value("name", std::string{}),
                channel_json.value("description", std::string{})
            );

            const std::string channel_uuid = channel_json.value("uuid", std::string{});
            if (channel_uuid.empty())
                continue;
            channel->set_uuid_str(channel_uuid);
            for (const auto &thread_uuid : read_string_array(channel_json, "thread_uuids"))
                channel->append_uuid(thread_uuid);
            _channels_by_uuid[channel_uuid] = channel;
        }
    }

    if (root.contains("threads") && root["threads"].is_array()) {
        for (const auto &thread_json : root["threads"]) {
            auto thread = std::make_shared<Thread>(
                thread_json.value("title", std::string{}),
                thread_json.value("message", std::string{})
            );

            const std::string thread_uuid = thread_json.value("uuid", std::string{});
            if (thread_uuid.empty())
                continue;
            thread->set_uuid_str(thread_uuid);
            if (thread_json.contains("comments") && thread_json["comments"].is_array()) {
                for (const auto &reply_json : thread_json["comments"]) {
                    if (reply_json.is_string())
                        thread->append_message(reply_json.get<std::string>());
                }
            }
            _threads_by_uuid[thread_uuid] = thread;
        }
    }

    // rebuild the parent child links from uuids so the live graph matches the persisted one
    for (const auto &[channel_uuid, channel] : _channels_by_uuid) {
        for (const auto &[team_uuid, team] : _teams_by_uuid) {
            (void)team_uuid;
            for (const auto &team_channel_uuid : team->get_sub_uuids()) {
                if (team_channel_uuid == channel_uuid)
                    team->append_sub_places(channel);
            }
        }
    }

    for (const auto &[thread_uuid, thread] : _threads_by_uuid) {
        for (const auto &[channel_uuid, channel] : _channels_by_uuid) {
            (void)channel_uuid;
            for (const auto &channel_thread_uuid : channel->get_sub_uuids()) {
                if (channel_thread_uuid == thread_uuid)
                    channel->append_sub_places(thread);
            }
        }
    }

    // rebuild per user runtime team pointers from persisted membership uuids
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