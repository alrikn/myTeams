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
#include <vector>
#include "Command.hpp"

class Server
{
    private:
        int _server_fd;
        int _port;
        std::string _root;
        std::unordered_map<int, Client> _clients; //keyed by control fd
        std::vector<pollfd> _fds; //list of all fd (including the server) that we can loop through
        Command _command; //internal command that we will use to avoid remaking one each time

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
        Server(int port, const std::string& root);
        ~Server();
        void run();

        // helpers called by handlers
        void remove_client(int client_fd);
        //void send_reply(int fd, int code, const std::string& message);
};

/*funcs from server_helper*/



/*command funcs (we'll have to move all this to a command class)*/

/*helper to command func (we'll have to move all this to private command class methods*/


#endif
