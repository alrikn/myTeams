/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Command
*/

#ifndef INCLUDED_COMMAND_HPP
    #define INCLUDED_COMMAND_HPP
#include <cstddef>
#include <filesystem>
#include <netinet/in.h>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>
#include "Map.hpp"


class Server;
class Connexion;

class Command
{
    private:

        int check_end_of_file(const char *buffer, const int buffer_size);

    protected:
    public:
        Command() = default;
        ~Command() = default;
        void execute_command(Server& server, Connexion& client, const std::string line);

        Cmd cmd;
        int argc = 0;
        std::string command_str = "UNKNOWN";
        std::string arg;//ingle string argument (rest of line), empty if none


};

void handle_HELP(Server &server, Connexion &client, std::vector<std::string>& args); //show help
void handle_SEND(Server &server, Connexion &client, std::vector<std::string>& args); //show help //send a private message to a user
void handle_MESSAGES(Server &server, Connexion &client, std::vector<std::string>& args); //show help //list all messages exchanged with a user
void handle_LOGIN(Server &server, Connexion &client, std::vector<std::string>& args); //show help
void handle_LOGOUT(Server &server, Connexion &client, std::vector<std::string>& args); //show help
void handle_CREATE(Server &server, Connexion &client, std::vector<std::string>& args); //show help
void handle_USERS(Server &server, Connexion &client, std::vector<std::string>& args); //show help
void handle_INFO(Server &server, Connexion &client, std::vector<std::string>& args); //show help
void handle_USE(Server &server, Connexion &client, std::vector<std::string>& args); //show help
void handle_LIST(Server &server, Connexion &client, std::vector<std::string>& args); //show help
void handle_SUBSCRIBE(Server &server, Connexion &client, std::vector<std::string>& args); //show help
//void handle_SUBSCRIBED(Server &server, Connexion &client, std::vector<std::string>& args); //this one is fucked for now. first we need to fix the protocol
void handle_UNSUBSCRIBE(Server &server, Connexion &client, std::vector<std::string>& args); //show help

using Handler = void (*)(Server&, Connexion&, std::vector<std::string>& args);

//every command needs to take as input server, client, vector<string> args
static const std::unordered_map<Cmd, Handler> handlers = {
    {Cmd::HELP, handle_HELP},
    {Cmd::SEND, handle_SEND},
    {Cmd::MESSAGES, handle_MESSAGES},
    {Cmd::LOGIN, handle_LOGIN},
    {Cmd::LOGOUT, handle_LOGOUT},
    {Cmd::CREATE, handle_CREATE},
    {Cmd::USERS, handle_USERS},
    {Cmd::INFO, handle_INFO},
    {Cmd::USE, handle_USE},
    {Cmd::LIST, handle_LIST},
    {Cmd::SUBSCRIBE, handle_SUBSCRIBE},
    //{Cmd::SUBSCRIBED, handle_SUBSCRIBED},
    {Cmd::UNSUBSCRIBE, handle_UNSUBSCRIBE},
};


#endif
