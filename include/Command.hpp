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

//checking if each command needs a login. (if true, then it needs login)
static const std::unordered_map<Cmd, bool> login_map = {
    {Cmd::USER, false},
    {Cmd::PASS, false}, //because pwd is what sets it to true
    {Cmd::CWD, true},
    {Cmd::CDUP, true},
    {Cmd::QUIT, false},
    {Cmd::DELE, true},
    {Cmd::PWD, true},
    {Cmd::PASV, true},
    {Cmd::PORT, true},
    {Cmd::HELP, false},
    {Cmd::NOOP, false},
    {Cmd::RETR, true},
    {Cmd::STOR, true},
    {Cmd::LIST, true},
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


#endif
