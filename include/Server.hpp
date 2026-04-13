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
#include <string>
#include <sys/poll.h>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "Command.hpp"


class UserSession; //forward declare


class Thread {
    public:
        std::string thread_title;
        std::string thread_init_message;
        uuid_t uuid;
        std::string uuid_str;
        std::string name;
        std::vector<std::string> comments; //list of all comments of the thread
};

class Channel {
    public:
        std::string channel_name;
        std::string channel_description;
        uuid_t uuid;
        std::string uuid_str;
        std::string name;
        std::vector<std::string> thread_uuids; //list of all thread uuids of the channel
        std::vector<std::shared_ptr<Thread>> threads; //list of all threads
};

class Team {
    public:
        std::string team_name;
        std::string team_description;
        uuid_t uuid;
        std::string uuid_str;
        std::string name;
        std::vector<std::string> channel_uuids; //list of all channel uuids of the team
        std::vector<std::shared_ptr<Channel>> channels; //list of all channels
};


class Server
{
    private:
        int _server_fd;
        int _port;
        std::unordered_map<int, Connexion> _clients; //keyed by control fd
        std::vector<pollfd> _fds; //list of all fd (including the server) that we can loop through
        Command _command; //internal command that we will use to avoid remaking one each time


        //new uui stuff
        //std::unordered_map<int, UserSession> _sessions;
        //std::unordered_map<std::string, std::unordered_set<int>> _fds_by_user_uuid;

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


        std::unordered_map<std::string, UserSession> _users_by_uuid;

        std::unordered_map<std::string, std::string> _uuid_by_name; //probs gonna delete this one



        void run();

        // helpers called by handlers
        void remove_client(int client_fd);
        //void send_reply(int fd, int code, const std::string& message);

        UserSession *find_user_by_uuid(const std::string &uuid);
        UserSession &get_or_create_user_by_name(const std::string &name);
        static std::string generate_uuid_string();
        std::vector<PrivateMessage> _private_messages;


        //we also have a list of all the teams that currently exist.
        std::unordered_map<std::string, std::shared_ptr<Team>> _teams_by_uuid; //keyed by team uuid

        //all the channels
        std::unordered_map<std::string, std::shared_ptr<Channel>> _channels_by_uuid; //keyed by channel uuid

        //all the threads
        std::unordered_map<std::string, std::shared_ptr<Thread>> _threads_by_uuid; //keyed by thread uuid
};

#endif
