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


enum class Cmd {
    HELP, //show help
    LOGIN, //set the user_name used by client
    LOGOUT, //disconnect the client from the server
    USERS, //get the list of all users that exist on the domain
    USER, // get details about the requested user
    SEND, //send a message to specific user
    MESSAGES, //list all messages exchanged with the specified user
    SUBSCRIBE, //subscribe to the events of a team and its sub directories (enable reception of all events from a team)
    SUBSCRIBED, //list all subscribed teams or list all users subscribed to a team
    UNSUBSCRIBE, //unsubscribe from a team
    USE, //Sets the command context to a team/channel/thread
    CREATE, //based on the context, create the sub resource
    LIST, //based on the context, list all the sub resources
    INFO, //based on the context, display details of the current resource
    UNKNOWN
};

//for finding the correct command
const std::unordered_map<std::string, Cmd> cmd_map = {
    {"/help", Cmd::HELP},
    {"/login", Cmd::LOGIN},
    {"/logout", Cmd::LOGOUT},
    {"/users", Cmd::USERS},
    {"/user", Cmd::USER},
    {"/send", Cmd::SEND},
    {"/messages", Cmd::MESSAGES},
    {"/subscribe", Cmd::SUBSCRIBE},
    {"/subscribed", Cmd::SUBSCRIBED},
    {"/unsubscribe", Cmd::UNSUBSCRIBE},
    {"/use", Cmd::USE},
    {"/create", Cmd::CREATE},
    {"/list", Cmd::LIST},
    {"/info", Cmd::INFO},
    //{Cmd::UNKNOWN, "UNKNOWN"}, if not in list we'll return unknown
};

/* I don't yet knwo what goes on with help
const std::unordered_map<std::string, std::string> help_map = {
    {"USER", "The USER command is for identifying the user\n"},
    {"PASS", "The PASS command is for setting the password\n"},
    {"CWD", "The CWD command to change directories\n"},
    {"CDUP", "The CDUP command is to change the directory to the parent directory\n"},
    {"QUIT", "The QUIT command is to quit the ftp client\n"},
    {"DELE", "The DELE command is to delete a file\n"},
    {"PWD", "The PWD command is to print the working directory\n"},
    {"PASV", "The PASV command open a server side port\n"},
    {"PORT", "The PORT command is to open a client side port\n"},
    {"HELP", "The HELP command displays this help message\n"},
    {"NOOP", "The NOOP command does nothing\n"},
    {"RETR", "The RETR command gets a file from the server\n"},
    {"STOR", "The STOR command puts a client side file on the server\n"},
    {"LIST", "The LIST command returns a list of files and directories\n"},
};
*/

//here we define hoew many arguments each command takes. (sometimes arguments are optional
//to define this )
static const std::unordered_map<Cmd, std::tuple<int, int>> args_map = {
    {Cmd::HELP, {0,0}},
    {Cmd::LOGIN, {1,1}},
    {Cmd::LOGOUT, {0,0}},
    {Cmd::USERS, {0,0}},
    {Cmd::USER, {1,1}},
    {Cmd::SEND, {2, 2}}, //at least 2 arguments,
    {Cmd::MESSAGES, {1,1}},
    {Cmd::SUBSCRIBE, {1,1}},
    {Cmd::SUBSCRIBED, {0,1}}, //0 or 1
    {Cmd::UNSUBSCRIBE, {1,1}},
    {Cmd::USE, {1,3}}, //1 to 3
    {Cmd::CREATE, {1,2}}, //at least 1, at most 2
    {Cmd::LIST, {0,1}}, //0 or 1
    {Cmd::INFO, {0,0}},

};

//checking if each command needs a login. (if true, then it needs login)
static const std::unordered_map<Cmd, bool> login_map = {

    {Cmd::HELP, false},
    {Cmd::LOGIN, false},
    {Cmd::LOGOUT, true},
    {Cmd::USERS, true},
    {Cmd::USER, true},
    {Cmd::SEND, true},
    {Cmd::MESSAGES, true},
    {Cmd::SUBSCRIBE, true},
    {Cmd::SUBSCRIBED, true},
    {Cmd::UNSUBSCRIBE, true},
    {Cmd::USE, true},
    {Cmd::CREATE, true},
    {Cmd::LIST, true},
    {Cmd::INFO, true},
    //{Cmd::UNKNOWN, "UNKNOWN"}, if not in list we'll return unknown
};

class Server;
class Client;

class Command
{
    private:
        std::tuple<int, sockaddr_in> handle_pasv_socket(int control_fd);
        void send_pasv_address(Client& client);
        void ls_helper(std::string workdir_str, Client& client);
        std::filesystem::path resolve_path(const std::filesystem::path& ftp_root,const std::filesystem::path& cwd,const std::filesystem::path& user_path);
        bool is_inside_root(const std::filesystem::path& root, const std::filesystem::path& target);
        int check_end_of_file(const char *buffer, const int buffer_size);
    
        Server *server; //i have to put a pointer to it otherwise the will not let me (forward declaring shenanigans)
        Client *client; //i have to put a pointer to it otherwise the will not let me (forward declaring shenanigans)
    protected:
    public:
        Command() = default;
        ~Command() = default;
        void execute_command(Server& server, Client& client, const std::string line);

        Cmd cmd;
        int argc = 0;
        std::string command_str = "UNKNOWN";
        std::string arg;//ingle string argument (rest of line), empty if none

        void handle_USER();
        void handle_PASS();
        void handle_CWD();
        void handle_DELE();
        void handle_RETR();
        void handle_CDUP();
        void handle_LIST();
        void handle_PASV();
        void handle_PWD();
        void handle_NOOP();
        void handle_QUIT();
        void handle_HELP();
        void handle_PORT();
        void handle_STOR();
};

using Handler = void (Command::*)();
/*
static const std::unordered_map<Cmd, Handler> handlers = {
    {Cmd::USER, &Command::handle_USER},
    {Cmd::PASS, &Command::handle_PASS},
    {Cmd::CWD, &Command::handle_CWD},
    {Cmd::DELE, &Command::handle_DELE},
    {Cmd::RETR, &Command::handle_RETR},
    {Cmd::CDUP, &Command::handle_CDUP},
    {Cmd::LIST, &Command::handle_LIST},
    {Cmd::PASV, &Command::handle_PASV},
    {Cmd::PWD, &Command::handle_PWD},
    {Cmd::NOOP, &Command::handle_NOOP},
    {Cmd::QUIT, &Command::handle_QUIT},
    {Cmd::HELP, &Command::handle_HELP},
    {Cmd::PORT, &Command::handle_PORT},
    {Cmd::STOR, &Command::handle_STOR},
        };

*/
#endif
