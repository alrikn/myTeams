/*
** EPITECH PROJECT, 2026
** cli_parser
** File description:
** I still have not decided if the parser
** should be a class or just some functions
*/

#include <boost/algorithm/string.hpp>
#include <cctype>
#include <cstddef>
#include <string>
#include "Parser.hpp"

ParsedCommand parse_cli_command_line(const std::string &line)
{
    ParsedCommand result;
    size_t i = 0;
    size_t cmd_start = 0;
    std::string arg;

    while (i < line.size() && line[i] == ' ') //this will skip as much spaces before the command
        i++;
    cmd_start = i;
    while (i < line.size() && line[i] != ' ') //starting from the command until we finish it
        i++;
    result.command = line.substr(cmd_start, i - cmd_start); //get the command word
    if (result.command.empty()) {
        result.error = "Empty line";
        return result;
    }
    while (i < line.size()) { //time for parsing the arguments of the command!!
        while (i < line.size() && line[i] == ' ')
            i++;
        if (i >= line.size())
            break;
        if (line[i] != '"') { //check the arguments starts with '"'.
            result.error = "Arguments must be surrounded by doubles quotes";
            return result;
        }
        i++;
        arg = "";
        while (i < line.size() && line[i] != '"') { //read until we reach the end
            arg += line[i];
            i++;
        }
        if (i >= line.size()) {
            result.error = "Missing final double quote.";
            return result;
        }
        i++;
        result.args.push_back(arg);
    }
    result.ok = true; //ezz
    return result;
}