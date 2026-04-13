/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** Basic poll-based MyTeams server
*/

#include "Server.hpp"

#include "Parser.hpp"

extern "C" {
    #include "logging_server.h"
}

#include <algorithm>
#include <arpa/inet.h>
#include <cstring>
#include <iomanip>
#include <iterator>
#include <iostream>
#include <netinet/in.h>
#include <random>
#include <sstream>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>

namespace {
constexpr int READ_BUFFER_SIZE = 4096;
constexpr int MAX_NAME_LENGTH = 32;
constexpr int MAX_BODY_LENGTH = 512;
constexpr int UUID_GROUPS[] = {8, 4, 4, 4, 12};
}

Server::Server(int port) : _port(port)
{
    _server_fd = create_server_socket(_port);
    add_poll_fd(_server_fd);
}

Server::~Server()
{
    for (auto &entry : _sessions)
        close(entry.first);
    if (_server_fd >= 0)
        close(_server_fd);
}

int Server::create_server_socket(int port) const
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
        throw std::runtime_error("socket failed");
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_fd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        close(server_fd);
        throw std::runtime_error("bind failed");
    }
    if (listen(server_fd, 64) < 0) {
        close(server_fd);
        throw std::runtime_error("listen failed");
    }
    return server_fd;
}

void Server::add_poll_fd(int fd)
{
    pollfd pfd{};
    pfd.fd = fd;
    pfd.events = POLLIN;
    _fds.push_back(pfd);
}

void Server::send_line(int fd, const std::string &line) const
{
    std::string payload = line + "\n";
    size_t sent = 0;

    while (sent < payload.size()) {
        ssize_t n = write(fd, payload.data() + sent, payload.size() - sent);
        if (n <= 0)
            return;
        sent += static_cast<size_t>(n);
    }
}

void Server::send_error(int fd, const std::string &code, const std::string &message) const
{
    if (message.empty()) {
        send_line(fd, "ERR " + code);
        return;
    }
    send_line(fd, "ERR " + code + " " + quote_field(message));
}

void Server::send_ok(int fd, const std::string &payload) const
{
    send_line(fd, "OK " + payload);
}

bool Server::require_login(const ClientSession &session) const
{
    return !session.logged_user_uuid.empty();
}

User *Server::find_user_by_uuid(const std::string &uuid)
{
    auto it = _users_by_uuid.find(uuid);

    if (it == _users_by_uuid.end())
        return nullptr;
    return &it->second;
}

const User *Server::find_user_by_uuid(const std::string &uuid) const
{
    auto it = _users_by_uuid.find(uuid);

    if (it == _users_by_uuid.end())
        return nullptr;
    return &it->second;
}

std::string Server::generate_uuid_string()
{
    static std::random_device rd;
    static std::mt19937_64 gen(rd());
    std::uniform_int_distribution<unsigned int> dist(0, 15);
    std::ostringstream oss;

    for (size_t i = 0; i < std::size(UUID_GROUPS); ++i) {
        for (int j = 0; j < UUID_GROUPS[i]; ++j)
            oss << std::hex << std::nouppercase << dist(gen);
        if (i + 1 < std::size(UUID_GROUPS))
            oss << "-";
    }
    return oss.str();
}

User &Server::get_or_create_user_by_name(const std::string &name)
{
    auto it = _uuid_by_name.find(name);

    if (it != _uuid_by_name.end())
        return _users_by_uuid.at(it->second);
    User user{};
    user.name = name;
    user.uuid = generate_uuid_string();
    _uuid_by_name[user.name] = user.uuid;
    _users_by_uuid[user.uuid] = user;
    server_event_user_created(user.uuid.c_str(), user.name.c_str());
    return _users_by_uuid.at(user.uuid);
}

void Server::on_client_disconnect(ClientSession &session)
{
    if (session.logged_user_uuid.empty())
        return;
    auto fds_it = _fds_by_user_uuid.find(session.logged_user_uuid);

    if (fds_it != _fds_by_user_uuid.end()) {
        fds_it->second.erase(session.fd);
        User *user = find_user_by_uuid(session.logged_user_uuid);
        if (user != nullptr)
            user->connected_count = static_cast<int>(fds_it->second.size());
        if (fds_it->second.empty()) {
            if (user != nullptr)
                server_event_user_logged_out(user->uuid.c_str());
            _fds_by_user_uuid.erase(fds_it);
        }
    }
    session.logged_user_uuid.clear();
}

void Server::remove_client(int client_fd)
{
    auto session_it = _sessions.find(client_fd);

    if (session_it != _sessions.end()) {
        on_client_disconnect(session_it->second);
        _sessions.erase(session_it);
    }
    close(client_fd);
    _fds.erase(std::remove_if(_fds.begin(), _fds.end(), [client_fd](const pollfd &pfd) {
        return pfd.fd == client_fd;
    }), _fds.end());
}

void Server::accept_new_client()
{
    sockaddr_in client_addr{};
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(_server_fd, reinterpret_cast<sockaddr *>(&client_addr), &client_len);

    if (client_fd < 0)
        return;
    add_poll_fd(client_fd);
    ClientSession session{};
    session.fd = client_fd;
    _sessions[client_fd] = session;
    send_ok(client_fd, "WELCOME");
}

void Server::process_client_line(ClientSession &session, const std::string &line)
{
    ParsedCommand parsed = parse_cli_command_line(line);

    if (!parsed.ok) {
        send_error(session.fd, "BAD_REQUEST", parsed.error);
        return;
    }
    if (parsed.command == "/help") {
        send_ok(session.fd, "HELP " + quote_field(
            "Supported: /help /login /logout /users /user /send /messages"));
        return;
    }
    if (parsed.command == "/login") {
        if (parsed.args.size() != 1) {
            send_error(session.fd, "BAD_REQUEST", "usage: /login \"user_name\"");
            return;
        }
        if (parsed.args[0].empty() || parsed.args[0].size() > MAX_NAME_LENGTH) {
            send_error(session.fd, "BAD_REQUEST", "invalid user name length");
            return;
        }
        User &user = get_or_create_user_by_name(parsed.args[0]);

        if (session.logged_user_uuid == user.uuid) {
            send_ok(session.fd, "LOGIN " + quote_field(user.uuid) + " " + quote_field(user.name));
            return;
        }
        if (!session.logged_user_uuid.empty())
            on_client_disconnect(session);
        session.logged_user_uuid = user.uuid;
        _fds_by_user_uuid[user.uuid].insert(session.fd);
        user.connected_count = static_cast<int>(_fds_by_user_uuid[user.uuid].size());
        if (user.connected_count == 1)
            server_event_user_logged_in(user.uuid.c_str());
        send_ok(session.fd, "LOGIN " + quote_field(user.uuid) + " " + quote_field(user.name));
        return;
    }
    if (parsed.command == "/logout") {
        if (!require_login(session)) {
            send_error(session.fd, "UNAUTHORIZED");
            return;
        }
        User *user = find_user_by_uuid(session.logged_user_uuid);
        if (user == nullptr) {
            send_error(session.fd, "UNAUTHORIZED");
            return;
        }
        send_ok(session.fd, "LOGOUT " + quote_field(user->uuid) + " " + quote_field(user->name));
        on_client_disconnect(session);
        return;
    }
    if (parsed.command == "/users") {
        if (!require_login(session)) {
            send_error(session.fd, "UNAUTHORIZED");
            return;
        }
        send_ok(session.fd, "USERS_BEGIN " + std::to_string(_users_by_uuid.size()));
        for (const auto &entry : _users_by_uuid) {
            const User &user = entry.second;
            send_ok(session.fd, "USER_ITEM " + quote_field(user.uuid) + " " +
                quote_field(user.name) + " " + std::to_string(user.connected_count > 0));
        }
        send_ok(session.fd, "USERS_END");
        return;
    }
    if (parsed.command == "/user") {
        if (!require_login(session)) {
            send_error(session.fd, "UNAUTHORIZED");
            return;
        }
        if (parsed.args.size() != 1) {
            send_error(session.fd, "BAD_REQUEST", "usage: /user \"user_uuid\"");
            return;
        }
        const User *user = find_user_by_uuid(parsed.args[0]);
        if (user == nullptr) {
            send_error(session.fd, "UNKNOWN_USER", parsed.args[0]);
            return;
        }
        send_ok(session.fd, "USER " + quote_field(user->uuid) + " " +
            quote_field(user->name) + " " + std::to_string(user->connected_count > 0));
        return;
    }
    if (parsed.command == "/send") {
        if (!require_login(session)) {
            send_error(session.fd, "UNAUTHORIZED");
            return;
        }
        if (parsed.args.size() != 2) {
            send_error(session.fd, "BAD_REQUEST", "usage: /send \"user_uuid\" \"message\"");
            return;
        }
        if (parsed.args[1].empty() || parsed.args[1].size() > MAX_BODY_LENGTH) {
            send_error(session.fd, "BAD_REQUEST", "invalid message length");
            return;
        }
        const User *receiver = find_user_by_uuid(parsed.args[0]);
        if (receiver == nullptr) {
            send_error(session.fd, "UNKNOWN_USER", parsed.args[0]);
            return;
        }
        PrivateMessage msg{};
        msg.sender_uuid = session.logged_user_uuid;
        msg.receiver_uuid = receiver->uuid;
        msg.body = parsed.args[1];
        msg.timestamp = std::time(nullptr);
        _private_messages.push_back(msg);
        server_event_private_message_sended(
            msg.sender_uuid.c_str(),
            msg.receiver_uuid.c_str(),
            msg.body.c_str());
        auto online_it = _fds_by_user_uuid.find(receiver->uuid);
        if (online_it != _fds_by_user_uuid.end()) {
            for (int fd : online_it->second) {
                send_line(fd, "EVENT PRIVATE_MESSAGE " +
                    quote_field(msg.sender_uuid) + " " + quote_field(msg.body));
            }
        }
        send_ok(session.fd, "SEND");
        return;
    }
    if (parsed.command == "/messages") {
        if (!require_login(session)) {
            send_error(session.fd, "UNAUTHORIZED");
            return;
        }
        if (parsed.args.size() != 1) {
            send_error(session.fd, "BAD_REQUEST", "usage: /messages \"user_uuid\"");
            return;
        }
        if (find_user_by_uuid(parsed.args[0]) == nullptr) {
            send_error(session.fd, "UNKNOWN_USER", parsed.args[0]);
            return;
        }
        std::vector<const PrivateMessage *> filtered;
        for (const auto &msg : _private_messages) {
            bool same_conversation =
                (msg.sender_uuid == session.logged_user_uuid && msg.receiver_uuid == parsed.args[0]) ||
                (msg.sender_uuid == parsed.args[0] && msg.receiver_uuid == session.logged_user_uuid);
            if (same_conversation)
                filtered.push_back(&msg);
        }
        send_ok(session.fd, "MESSAGES_BEGIN " + std::to_string(filtered.size()));
        for (const PrivateMessage *msg : filtered) {
            send_ok(session.fd, "MESSAGE_ITEM " + quote_field(msg->sender_uuid) +
                " " + std::to_string(static_cast<long long>(msg->timestamp)) +
                " " + quote_field(msg->body));
        }
        send_ok(session.fd, "MESSAGES_END");
        return;
    }
    send_error(session.fd, "NOT_IMPLEMENTED", parsed.command);
}

void Server::handle_client_read(int client_fd)
{
    auto it = _sessions.find(client_fd);
    if (it == _sessions.end())
        return;
    ClientSession &session = it->second;
    char buffer[READ_BUFFER_SIZE];
    ssize_t n = read(client_fd, buffer, sizeof(buffer));

    if (n <= 0) {
        remove_client(client_fd);
        return;
    }
    session.read_buffer.append(buffer, static_cast<size_t>(n));
    size_t line_end = 0;

    while ((line_end = session.read_buffer.find('\n')) != std::string::npos) {
        std::string line = session.read_buffer.substr(0, line_end);
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        session.read_buffer.erase(0, line_end + 1);
        if (!line.empty())
            process_client_line(session, line);
    }
}

void Server::run()
{
    while (_running) {
        if (poll(_fds.data(), _fds.size(), -1) < 0) {
            std::cout << "poll failed" << std::endl;
            break;
        }
        std::vector<int> disconnected;
        for (const pollfd &fd_entry : _fds) {
            if (fd_entry.revents & (POLLERR | POLLHUP | POLLNVAL)) {
                if (fd_entry.fd != _server_fd)
                    disconnected.push_back(fd_entry.fd);
                continue;
            }
            if (!(fd_entry.revents & POLLIN))
                continue;
            if (fd_entry.fd == _server_fd)
                accept_new_client();
            else
                handle_client_read(fd_entry.fd);
        }
        for (int fd : disconnected)
            remove_client(fd);
    }
}
