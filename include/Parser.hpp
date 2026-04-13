/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Parser
*/

#ifndef INCLUDED_PARSER_HPP
    #define INCLUDED_PARSER_HPP
#include <vector>
#include <string>

class Command;

//we'll have to change this func to be the one below
Command parse_command(Command &command, const std::string& line);


struct ParsedCommand {
    bool ok = false;
    std::string command;
    std::vector<std::string> args;
    std::string error;
};

ParsedCommand parse_cli_command_line(const std::string &line);
ParsedCommand parse_protocol_line(const std::string &line);
std::string quote_field(const std::string &input);

#endif
