/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** Parser utilities for CLI commands and protocol lines
*/

#ifndef INCLUDED_PARSER_HPP
    #define INCLUDED_PARSER_HPP

    #include <string>
    #include <vector>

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
