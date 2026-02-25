/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Command
*/

#ifndef INCLUDED_COMMAND_HPP
    #define INCLUDED_COMMAND_HPP
#include <string>
#include <unordered_map>


enum class Cmd {
    USER,
    PASS,
    CWD,
    CDUP,
    QUIT,
    DELE,
    PWD,
    PASV,
    PORT,
    HELP,
    NOOP,
    RETR,
    STOR,
    LIST,
    UNKNOWN,
};

//for finding the correct command
const std::unordered_map<std::string, Cmd> cmd_map = {
    {"USER", Cmd::USER},
    {"PASS", Cmd::PASS},
    {"CWD", Cmd::CWD},
    {"CDUP", Cmd::CDUP},
    {"QUIT", Cmd::QUIT},
    {"DELE", Cmd::DELE},
    {"PWD", Cmd::PWD},
    {"PASV", Cmd::PASV},
    {"PORT", Cmd::PORT},
    {"HELP", Cmd::HELP},
    {"NOOP", Cmd::NOOP},
    {"RETR", Cmd::RETR},
    {"STOR", Cmd::STOR},
    {"LIST", Cmd::LIST},
    //{Cmd::UNKNOWN, "UNKNOWN"}, if not in list we'll return unknown
};

//struct Command {
//    Cmd cmd;
//    std::string arg;//ingle string argument (rest of line), empty if none
//};

class Server;
class Client;

class Command
{
    private:
    protected:
    public:
        Command() = default;
        ~Command() = default;
        void execute_command(Server& server, Client& client, const std::string line);

        Cmd cmd;
        std::string command_str = "UNKNOWN";
        std::string arg;//ingle string argument (rest of line), empty if none
};


#endif
