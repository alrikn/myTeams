/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Connexion
*/

#ifndef INCLUDED_CLIENT_HPP
    #define INCLUDED_CLIENT_HPP


#include <string>
#include <unordered_map>
    #include <vector>
    #include <netinet/in.h>
    #include <uuid/uuid.h>
    #include <sstream>
    #include <iostream>
    #include <filesystem>

enum DataMode {
    NONE,
    ACTIVE,
    PASSIVE
};

struct PrivateMessage {
    std::string sender_uuid;
    std::string receiver_uuid;
    std::string body;
    std::time_t timestamp = 0;
};

class Thread {
    public:
        std::string thread_title;
        std::string thread_init_message;
        uuid_t uuid;
        std::string name;
        std::vector<std::string> comments; //list of all comments of the thread
};

class Channel {
    public:
        std::string channel_name;
        std::string channel_description;
        uuid_t uuid;
        std::string name;
        std::vector<Thread> threads; //list of all threads
};

class Team {
    public:
        std::string team_name;
        std::string team_description;
        uuid_t uuid;
        std::string name;
        std::vector<Channel> channels; //list of all channels
};

class UserSession {
    public:
    uuid_t uuid;
    std::string uuid_str;
    std::string username;
    std::unordered_map<std::string, std::vector<PrivateMessage>> private_messages; //keyed by other client's uuid, value is list of messages with that client
    std::vector<Team> teams;
    bool logged_in = false;
};

class Connexion {
    public:
        Connexion() = default;
        ~Connexion();

        UserSession session;
        bool logged_in = false; //if false, it means that UserSession can be safely overwritten
        int connected_count = 0;

        std::string username;//delete this

        std::string cmd_buffer;//accumulate partial reads until CRLF ? (dunno if needed, might keep doing it the old way)
        int control_fd = -1;

        //have a list of all the teams that the user belongs to

        void send_reply(int fd, int code, const std::string& message);
        //void reset_data_state();
        bool is_logged_in();
        //bool prepare_send(); //check if the client is logged in and cecks if client is logged in

};
#endif
