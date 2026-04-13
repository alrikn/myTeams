/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** Parser utilities
*/

#include "Parser.hpp"

#include <cctype>
#include <sstream>

static size_t skip_spaces(const std::string &input, size_t idx)
{
    while (idx < input.size() && std::isspace(static_cast<unsigned char>(input[idx])))
        idx += 1;
    return idx;
}

std::string quote_field(const std::string &input)
{
    std::string out = "\"";

    for (char c : input) {
        if (c == '\\' || c == '"')
            out.push_back('\\');
        out.push_back(c);
    }
    out.push_back('"');
    return out;
}

ParsedCommand parse_cli_command_line(const std::string &line)
{
    ParsedCommand parsed{};
    size_t i = skip_spaces(line, 0);

    if (i >= line.size()) {
        parsed.error = "empty command";
        return parsed;
    }
    size_t cmd_end = i;
    while (cmd_end < line.size() &&
        !std::isspace(static_cast<unsigned char>(line[cmd_end])))
        cmd_end += 1;
    parsed.command = line.substr(i, cmd_end - i);
    i = cmd_end;
    while (true) {
        i = skip_spaces(line, i);
        if (i >= line.size())
            break;
        if (line[i] != '"') {
            parsed.error = "arguments must be quoted with double quotes";
            return parsed;
        }
        i += 1;
        std::string value;
        bool closed = false;

        while (i < line.size()) {
            if (line[i] == '\\' && i + 1 < line.size() &&
                (line[i + 1] == '"' || line[i + 1] == '\\')) {
                value.push_back(line[i + 1]);
                i += 2;
                continue;
            }
            if (line[i] == '"') {
                i += 1;
                closed = true;
                break;
            }
            value.push_back(line[i]);
            i += 1;
        }
        if (!closed) {
            parsed.error = "missing closing quote";
            return parsed;
        }
        parsed.args.push_back(value);
        if (i < line.size() &&
            !std::isspace(static_cast<unsigned char>(line[i]))) {
            parsed.error = "invalid character after quoted argument";
            return parsed;
        }
    }
    parsed.ok = true;
    return parsed;
}

ParsedCommand parse_protocol_line(const std::string &line)
{
    ParsedCommand parsed{};
    size_t i = 0;

    while (true) {
        i = skip_spaces(line, i);
        if (i >= line.size())
            break;
        if (line[i] == '"') {
            i += 1;
            std::string value;
            bool closed = false;

            while (i < line.size()) {
                if (line[i] == '\\' && i + 1 < line.size() &&
                    (line[i + 1] == '"' || line[i + 1] == '\\')) {
                    value.push_back(line[i + 1]);
                    i += 2;
                    continue;
                }
                if (line[i] == '"') {
                    i += 1;
                    closed = true;
                    break;
                }
                value.push_back(line[i]);
                i += 1;
            }
            if (!closed) {
                parsed.error = "unterminated quoted field";
                return parsed;
            }
            parsed.args.push_back(value);
            continue;
        }
        size_t start = i;
        while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i])))
            i += 1;
        parsed.args.push_back(line.substr(start, i - start));
    }
    parsed.ok = !parsed.args.empty();
    return parsed;
}
