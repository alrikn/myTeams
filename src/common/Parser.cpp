/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** I still have not decided if the parser
** should be a class or just some functions
*/

#include <boost/algorithm/string.hpp>
#include <cctype>
#include <cstddef>
#include <string>
#include "Parser.hpp"
#include "Command.hpp"
#include <sstream>

// Source - https://stackoverflow.com/a/24841102
int countWords(const std::string& s)
{
    std::istringstream iss{s};
    return std::distance(std::istream_iterator<std::string>{iss},
                         std::istream_iterator<std::string>{});
}


Command parse_command(Command &command, const std::string& line)
{
    std::string temp_line = line; //so that we can use it without fear
    boost::trim(temp_line); //this should rmove the leading/trailing whitespace)
    // find first space
    size_t pos = temp_line.find(' ');
    std::string verb = (pos == std::string::npos) ? temp_line : temp_line.substr(0, pos);
    std::string rest = (pos == std::string::npos) ? "" : temp_line.substr(pos + 1);
    // uppercase verb (had to look this up)
    std::transform(verb.begin(), verb.end(), verb.begin(), ::tolower);
    Cmd c = Cmd::UNKNOWN;
    command.command_str = "UNKNOWN";
    auto it = cmd_map.find(verb);

    if (it != cmd_map.end()) {
        c = it->second;
        command.command_str = verb;
    }
    command.cmd = c;
    command.arg = rest;
    command.argc = countWords(rest);
    return command;
}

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
