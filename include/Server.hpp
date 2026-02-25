/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Server
*/

#ifndef INCLUDED_SERVER_HPP
    #define INCLUDED_SERVER_HPP

#include "Client.hpp"
#include <filesystem>
#include <iostream>
#include <netinet/in.h>
#include <sys/poll.h>
#include <tuple>
#include <unordered_map>
#include <vector>

class Server
{
    private:
        int _server_fd;
        int _port;
        std::string _root;
        std::unordered_map<int, Client> _clients; //keyed by control fd
        std::vector<pollfd> _fds; //list of all fd (including the server) that we can loop through

        void accept_new_client();
        void handle_client_event(int client_fd);
        void handle_event();

        //poll helpers might need them
        //std::vector<struct pollfd> build_pollfds();
    public:
        Server(int port, const std::string& root);
        ~Server();
        void run();

        // helpers called by handlers
        void remove_client(int client_fd);
        //void send_reply(int fd, int code, const std::string& message);
};

/*funcs from server_helper*/

int set_up_server_socket(int port);
void add_fd(std::vector<pollfd>& fds, int fd);


/*command funcs (we'll have to move all this to a command class)*/
void handle_USER(Server&, Client&, const std::string&);
void handle_PASS(Server&, Client&, const std::string&);
void handle_CWD(Server& server, Client& client, const std::string& arg);
void handle_DELE(Server& server, Client& client, const std::string& arg);
void handle_RETR(Server& server, Client& client, const std::string& arg);
void handle_CDUP(Server& server, Client& client);
void handle_LIST(Server& server, Client& client);
void handle_PASV(Server&, Client&);
void handle_PWD(Server&, Client&);
void handle_NOOP(Server&, Client&);
void handle_QUIT(Server&, Client&);

/*helper to command func (we'll have to move all this to private command class methods*/

std::tuple<int, sockaddr_in> handle_pasv_socket(int control_fd);
void send_pasv_address(Client& client);
void ls_helper(std::string workdir_str, Client& client);
std::filesystem::path resolve_path(const std::filesystem::path& ftp_root,const std::filesystem::path& cwd,const std::filesystem::path& user_path);
bool is_inside_root(const std::filesystem::path& root, const std::filesystem::path& target);

#endif
