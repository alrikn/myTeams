/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Command
*/

#ifndef INCLUDED_COMMAND_HPP
    #define INCLUDED_COMMAND_HPP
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

//struct Command {
//    Cmd cmd;
//    std::string arg;//ingle string argument (rest of line), empty if none
//};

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

        Server *server; //i have to put a pointer to it otherwise the will not let me (forward declaring shenanigans)
        Client *client; //i have to put a pointer to it otherwise the will not let me (forward declaring shenanigans)
    protected:
    public:
        Command() = default;
        ~Command() = default;
        void execute_command(Server& server, Client& client, const std::string line);

        Cmd cmd;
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
};

using Handler = void (Command::*)();

static const std::unordered_map<Cmd, Handler> handlers = {
    { Cmd::USER, &Command::handle_USER },
    { Cmd::PASS, &Command::handle_PASS },
    { Cmd::CWD,  &Command::handle_CWD  },
    { Cmd::DELE, &Command::handle_DELE },
    { Cmd::RETR, &Command::handle_RETR },
    { Cmd::CDUP, &Command::handle_CDUP },
    { Cmd::LIST, &Command::handle_LIST },
    { Cmd::PASV, &Command::handle_PASV },
    { Cmd::PWD,  &Command::handle_PWD  },
    { Cmd::NOOP, &Command::handle_NOOP },
    { Cmd::QUIT, &Command::handle_QUIT },
};


#endif
