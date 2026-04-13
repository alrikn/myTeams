/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Server
*/

#ifndef INCLUDED_SERVER_HPP
    #define INCLUDED_SERVER_HPP

#include "ClientManager.hpp"
#include <filesystem>
#include <iostream>
#include <netinet/in.h>
#include <sys/poll.h>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "Command.hpp"




struct PrivateMessage {
    std::string sender_uuid;
    std::string receiver_uuid;
    std::string body;
    std::time_t timestamp = 0;
};

struct ClientSession {
    int fd = -1;
    std::string read_buffer;
    std::string logged_user_uuid;
};

class Server
{
    private:
        int _server_fd;
        int _port;
        std::unordered_map<int, Client> _clients; //keyed by control fd
        std::vector<pollfd> _fds; //list of all fd (including the server) that we can loop through
        Command _command; //internal command that we will use to avoid remaking one each time


        //new uui stuff
        std::unordered_map<int, ClientSession> _sessions;
        std::unordered_map<std::string, Client> _users_by_uuid;
        std::unordered_map<std::string, std::string> _uuid_by_name;
        std::unordered_map<std::string, std::unordered_set<int>> _fds_by_user_uuid;
        std::vector<PrivateMessage> _private_messages;

        void accept_new_client();
        void handle_client_event(int client_fd);
        void handle_event();

        int set_up_server_socket(int port);
        void add_fd(std::vector<pollfd>& fds, int fd);

        //poll helpers might need them
        //std::vector<struct pollfd> build_pollfds();
        void socket_listen(int server_fd);
        sockaddr_in bind_socket(int port, int server_fd);
        int create_server_socket();


    public:
        Server(int port);
        ~Server();
        void run();

        // helpers called by handlers
        void remove_client(int client_fd);
        //void send_reply(int fd, int code, const std::string& message);

        Client *find_user_by_uuid(const std::string &uuid);
        Client &get_or_create_user_by_name(const std::string &name);
        static std::string generate_uuid_string();
};

#endif
