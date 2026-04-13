/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Client
*/

#ifndef INCLUDED_CLIENT_HPP
    #define INCLUDED_CLIENT_HPP


    #include <string>
    #include <vector>
    #include <netinet/in.h>
    #include <uuid/uuid.h>

enum DataMode {
    NONE,
    ACTIVE,
    PASSIVE
};

class Team {
    public:
        std::string team_name;
        std::string team_description;
        uuid_t uuid;
        std::string name;
        std::vector<std::string> channels; //list of all channels
};

class Channel {
    public:
        std::string channel_name;
        std::string channel_description;
        uuid_t uuid;
        std::string name;
        std::vector<std::string> threads; //list of all threads
};

class Thread {
    public:
        std::string thread_title;
        std::string thread_init_message;
        uuid_t uuid;
        std::string name;
        std::vector<std::string> comments; //list of all comments of the thread
};

class Client {
    public:
        uuid_t uuid;
        Client() = default;
        ~Client();

        bool logged_in = false;
        int connected_count = 0;

        std::string username;

        std::string cmd_buffer;//accumulate partial reads until CRLF ? (dunno if needed, might keep doing it the old way)
        int control_fd = -1;

        //have a list of all the teams that the user belongs to
        std::vector<Team> teams;

        //there are also personal messages with other clients.
        //so a vector of tuples (other_client_uuid, list of messages)
        std::vector<std::pair<uuid_t, std::vector<std::string>>> personal_messages;

        void send_reply(int fd, int code, const std::string& message);
        //void reset_data_state();
        bool is_logged_in();
        //bool prepare_send(); //check if the client is logged in and cecks if client is logged in
};
#endif
