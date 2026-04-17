/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Commands
*/

#include "ClientManager.hpp"
#include "Server.hpp"
#include "Parser.hpp"
#include <algorithm>
#include <arpa/inet.h>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <iterator>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "Command.hpp"
#include <fstream>
#include <iostream>

void Command::execute_command(Server& the_server, Connexion& the_client, const std::string line)
{
    parse_command(*this, line);
    if (cmd != Cmd::UNKNOWN && arg != "")
        std::cout << "[" << command_str << "]" << " arg = \"" << arg << "\"" << std::endl;
    else if (cmd != Cmd::UNKNOWN && arg == "")
        std::cout << "[" << command_str << "]" << std::endl;
    else
        std::cout << "Unknown command = " << line << std::endl;

    std::vector<std::string> args;
    std::string current;
    bool in_quotes = false;

    for (size_t i = 0; i < arg.size(); ++i) {
        char c = arg[i];

        if (c == '"') {
            in_quotes = !in_quotes;
        }
        else if (std::isspace(c) && !in_quotes) {
            if (!current.empty()) {
                args.push_back(current);
                current.clear();
            }
        }
        else {
            current += c;
        }
    }

    //push last token
    if (!current.empty()) {
        args.push_back(current);
    }

    if (cmd == Cmd::UNKNOWN) {
        the_client.send_reply(INVALID_COMMAND, "Command not recognised.");
        return;
    }

    auto login_it = login_map.find(cmd);
    bool needs_login = login_it->second;
    if (needs_login)
        if (!the_client.is_logged_in()) {
            std::cout << "a client tried to execute " << command_str << " without proper permissions" << std::endl;
            return;
        }

    auto it = handlers.find(cmd);
    if (it != handlers.end()) {
        if (the_client.session) {
            the_client.session->logged_in = true;
        }
        (it->second)(the_server, the_client, args);
    } else {
        the_client.send_reply(COMMAND_NOT_IMPLEMENTED, "Command not implemented.");
    }
}
