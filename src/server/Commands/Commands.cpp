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

    server = &the_server;
    client = &the_client;

    if (cmd == Cmd::UNKNOWN) {
        client->send_reply(client->control_fd, 500, "Command not recognised.");
        return;
    }

    auto login_it = login_map.find(cmd);
    bool needs_login = login_it->second;
    if (needs_login)
        if (!client->is_logged_in()) {
            std::cout << "a client tried to execute " << command_str << " without proper permissions" << std::endl;
            return;
        }

    auto it = handlers.find(cmd);
    if (it != handlers.end()) {
        (this->*(it->second))();
    } else {
        client->send_reply(client->control_fd, 500, "Command not implemented.");
    }
}