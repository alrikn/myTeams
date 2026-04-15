/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** ResponseFunctions
*/


#include "CLI.hpp"
#include <iostream>
#include <string>
extern "C" {
    #include "../libs/myteams/logging_client.h"
}


void failure(const Response& res)
{
    for (const auto& line : res.lines) {
        std::cout << line.raw << std::endl;
    }
}

void needs_login(const Response& res)
{
    for (const auto& line: res.lines)
        std::cout << line.raw << std::endl;
    client_error_unauthorized();
}

void invalid_command(const Response& res)
{
    for (const auto& line: res.lines)
        std::cout << line.raw << std::endl;
}

void invalid_arguments(const Response& res)
{
    for (const auto& line: res.lines)
        std::cout << line.raw << std::endl;
}

void already_exist(const Response& res)
{
    client_error_already_exist();
}

void unknown_user(const Response& res)
{
    //there should be only 1 line, only 1 argument
    std::string user_uuid = res.lines[0].args[0];

    client_error_unknown_user(user_uuid.c_str());
}

void unknown_team(const Response& res)
{
    std::string team__uuid = res.lines[0].args[0];
    client_error_unknown_team(team__uuid.c_str());
}

void unknown_channel(const Response& res)
{
    std::string channel__uuid = res.lines[0].args[0];
    client_error_unknown_channel(channel__uuid.c_str());
}

void unknown_thread(const Response& res)
{
    std::string thread__uuid = res.lines[0].args[0];
    client_error_unknown_thread(thread__uuid.c_str());
}

void unknown_message(const Response& res)
{
    for (const auto& line: res.lines)
        std::cout << line.raw << std::endl;
}

void command_not_implemented(const Response& res)
{
    for (const auto& line: res.lines)
        std::cout << line.raw << std::endl;
}