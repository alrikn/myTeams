/*
** EPITECH PROJECT, 2026
** cli_parser
** File description:
** I still have not decided if the parser
** should be a class or just some functions
*/

#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include "CLI.hpp"

/*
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
*/

Line parse_line(const std::string &raw)
{
    Line line;
    line.raw = raw;

    std::stringstream ss(raw);
    std::string item;

    while (std::getline(ss, item, '|')) {
        line.args.push_back(item);
    }

    return line;
}

Response parse_response(const std::string &line)
{
    std::string modified_line = line;
    modified_line.erase(std::remove(modified_line.begin(), modified_line.end(), '\r'), modified_line.end());
    std::istringstream iss(modified_line);
    Response res;
    iss >> res.code;
    //now we push the first space out of the way (cus after we take | as separators)
    iss.ignore(1); //skip first char

    std::string lines_str;
    //we parse every line until we reach the end of the response
    while (std::getline(iss, lines_str)) {
        if (!lines_str.empty() && lines_str.find_first_not_of(" \t\r\n") != std::string::npos) {

            Line l = parse_line(lines_str);
            res.lines.push_back(l);
            res.line_num += 1;
        } else {
            std::cout << "discarding: \"" << lines_str << "\"" << std::endl;
        }
    }
    return res;
}
