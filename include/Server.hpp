/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Server
*/

#ifndef INCLUDED_SERVER_HPP
    #define INCLUDED_SERVER_HPP

#include "ClientManager.hpp"
#include <memory>
#include <netinet/in.h>
#include <string>
#include <sys/poll.h>
#include <unordered_map>
#include <vector>
#include "Command.hpp"
#include "Environment.hpp"
#include "json.hpp"



class UserSession; //forward declare

class Server
{
    private:
        int _server_fd;
        int _port;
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
        //void sync_active_sessions_to_registry();


        /* thi part covers the save system*/
        nlohmann::json save_user_session(nlohmann::json &root, const std::shared_ptr<UserSession> &session);
        nlohmann::json save_team(nlohmann::json &root,  std::shared_ptr<Team> team);
        nlohmann::json save_channel(nlohmann::json &root, std::shared_ptr<Channel> channel);
        nlohmann::json save_thread(nlohmann::json &root, std::shared_ptr<Thread> thread);
        //nlohmann::json save_private_message(nlohmann::json &root, const PrivateMessage &message);
        //nlohmann::json save_thread_message(nlohmann::json &root, const Message &message);

        //for load
        void restore_teams(nlohmann::json &root);
        void restore_channels(nlohmann::json &root);
        void restore_threads(nlohmann::json &root);

        void link_teams();
        void link_channels();
        //((no threads, cus they don't have sub resources))

        void restore_users(nlohmann::json &root);


    public:
        Server(int port);
        ~Server();

        std::unordered_map<int, Connexion> _clients; //keyed by control fd

        std::unordered_map<std::string, std::shared_ptr<UserSession>> _users_by_uuid;

        std::unordered_map<std::string, std::string> _uuid_by_name; //probs gonna delete this one



        void run();

        // helpers called by handlers
        void remove_client(int client_fd);
        //void send_reply(int fd, int code, const std::string& message);

        std::shared_ptr<UserSession> find_user_by_uuid(const std::string &uuid);
        std::shared_ptr<UserSession> get_or_create_user_by_name(const std::string &name);
        static std::string generate_uuid_string();
        void load_state();
        void save_state();
        std::vector<PrivateMessage> _private_messages;


        //we also have a list of all the teams that currently exist.
        std::unordered_map<std::string, std::shared_ptr<Team>> _teams_by_uuid; //keyed by team uuid

        //all the channels
        std::unordered_map<std::string, std::shared_ptr<Channel>> _channels_by_uuid; //keyed by channel uuid

        //all the threads
        std::unordered_map<std::string, std::shared_ptr<Thread>> _threads_by_uuid; //keyed by thread uuid
};

#endif
