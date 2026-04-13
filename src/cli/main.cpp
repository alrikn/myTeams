/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** Basic myteams_cli
*/

#include "Parser.hpp"

extern "C" {
    #include "logging_client.h"
}

#include <arpa/inet.h>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <poll.h>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>

namespace {
constexpr int READ_BUFFER_SIZE = 4096;

bool parse_int_value(const std::string &value, int &out)
{
    try {
        size_t parsed = 0;
        int tmp = std::stoi(value, &parsed);
        if (parsed != value.size())
            return false;
        out = tmp;
        return true;
    } catch (const std::invalid_argument &) {
        return false;
    } catch (const std::out_of_range &) {
        return false;
    }
}

bool parse_time_value(const std::string &value, time_t &out)
{
    try {
        size_t parsed = 0;
        long long tmp = std::stoll(value, &parsed);
        if (parsed != value.size())
            return false;
        out = static_cast<time_t>(tmp);
        return true;
    } catch (const std::invalid_argument &) {
        return false;
    } catch (const std::out_of_range &) {
        return false;
    }
}
}

static void send_line(int fd, const std::string &line)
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

static void handle_server_line(
    const std::string &line,
    std::string &current_uuid,
    std::string &current_name)
{
    ParsedCommand parsed = parse_protocol_line(line);

    if (!parsed.ok || parsed.args.empty())
        return;
    const std::vector<std::string> &t = parsed.args;
    if (t[0] == "EVENT" && t.size() >= 4 && t[1] == "PRIVATE_MESSAGE") {
        client_event_private_message_received(t[2].c_str(), t[3].c_str());
        return;
    }
    if (t[0] == "OK") {
        if (t.size() >= 4 && t[1] == "LOGIN") {
            current_uuid = t[2];
            current_name = t[3];
            client_event_logged_in(current_uuid.c_str(), current_name.c_str());
            return;
        }
        if (t.size() >= 4 && t[1] == "LOGOUT") {
            client_event_logged_out(t[2].c_str(), t[3].c_str());
            current_uuid.clear();
            current_name.clear();
            return;
        }
        if (t.size() >= 5 && t[1] == "USER") {
            int user_status = 0;
            if (!parse_int_value(t[4], user_status))
                return;
            client_print_user(t[2].c_str(), t[3].c_str(), user_status);
            return;
        }
        if (t.size() >= 5 && t[1] == "USER_ITEM") {
            int user_status = 0;
            if (!parse_int_value(t[4], user_status))
                return;
            client_print_users(t[2].c_str(), t[3].c_str(), user_status);
            return;
        }
        if (t.size() >= 5 && t[1] == "MESSAGE_ITEM") {
            time_t timestamp = 0;
            if (!parse_time_value(t[3], timestamp))
                return;
            client_private_message_print_messages(
                t[2].c_str(),
                timestamp,
                t[4].c_str());
            return;
        }
        if (t.size() >= 3 && t[1] == "HELP") {
            std::cout << t[2] << std::endl;
            return;
        }
        return;
    }
    if (t[0] == "ERR") {
        if (t.size() >= 3 && t[1] == "UNKNOWN_USER") {
            client_error_unknown_user(t[2].c_str());
            return;
        }
        if (t.size() >= 2 && t[1] == "UNAUTHORIZED") {
            client_error_unauthorized();
            return;
        }
        if (t.size() >= 3)
            std::cout << "Error: " << t[1] << " - " << t[2] << std::endl;
        else if (t.size() >= 2)
            std::cout << "Error: " << t[1] << std::endl;
    }
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        std::cout << "USAGE: " << argv[0] << " ip port" << std::endl;
        return 84;
    }

    int port = std::atoi(argv[2]);
    if (port <= 0 || port > 65535) {
        std::cout << "Invalid port" << std::endl;
        return 84;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        std::cout << "socket creation failed" << std::endl;
        return 84;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) != 1) {
        std::cout << "Invalid IP address" << std::endl;
        close(sockfd);
        return 84;
    }
    if (connect(sockfd, reinterpret_cast<sockaddr *>(&server_addr), sizeof(server_addr)) < 0) {
        std::cout << "Connection failed" << std::endl;
        close(sockfd);
        return 84;
    }

    pollfd fds[2]{};
    fds[0].fd = STDIN_FILENO;
    fds[0].events = POLLIN;
    fds[1].fd = sockfd;
    fds[1].events = POLLIN;

    std::string read_buffer;
    std::string current_uuid;
    std::string current_name;
    bool running = true;

    while (running) {
        if (poll(fds, 2, -1) < 0) {
            std::cout << "poll failed" << std::endl;
            break;
        }
        if (fds[0].revents & POLLIN) {
            std::string line;
            if (!std::getline(std::cin, line)) {
                running = false;
            } else {
                if (line == "/exit" || line == "/quit") {
                    running = false;
                } else {
                    ParsedCommand parsed = parse_cli_command_line(line);
                    if (!parsed.ok) {
                        std::cout << "Input error: " << parsed.error << std::endl;
                    } else {
                        send_line(sockfd, line);
                    }
                }
            }
        }
        if (fds[1].revents & (POLLHUP | POLLERR | POLLNVAL)) {
            running = false;
            continue;
        }
        if (fds[1].revents & POLLIN) {
            char buffer[READ_BUFFER_SIZE];
            ssize_t n = read(sockfd, buffer, sizeof(buffer));

            if (n <= 0) {
                running = false;
                continue;
            }
            read_buffer.append(buffer, static_cast<size_t>(n));
            size_t pos = 0;
            while ((pos = read_buffer.find('\n')) != std::string::npos) {
                std::string line = read_buffer.substr(0, pos);
                if (!line.empty() && line.back() == '\r')
                    line.pop_back();
                read_buffer.erase(0, pos + 1);
                if (!line.empty())
                    handle_server_line(line, current_uuid, current_name);
            }
        }
    }

    if (!current_uuid.empty())
        client_event_logged_out(current_uuid.c_str(), current_name.c_str());
    close(sockfd);
    return 0;
}
