/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Connexion
*/

#ifndef INCLUDED_CLIENT_HPP
    #define INCLUDED_CLIENT_HPP

#include "Environment.hpp"
#include <ctime>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <netinet/in.h>
#include <uuid/uuid.h>

enum DataMode {
    NONE,
    ACTIVE,
    PASSIVE
};


const int MAX_NAME_LENGTH = 32;
const int MAX_DESCRIPTION_LENGTH = 255;
const int MAX_BODY_LENGTH = 512; //can be messsages

struct PrivateMessage {
    std::string sender_uuid;
    std::string receiver_uuid;
    std::string body;
    std::time_t timestamp = 0;
};

class Team;

class UserSession {
    public:
    uuid_t uuid;
    std::string uuid_str;
    std::string username;
    std::unordered_map<std::string, std::vector<PrivateMessage>> private_messages; //keyed by other client's uuid, value is list of messages with that client
    std::vector<std::shared_ptr<Team>> teams; //runtime convenience list used by command handlers
    //std::vector<std::string> team_uuids; //persisted memberships: relationships are restored on load
    std::shared_ptr<IPlace> current_place = nullptr; //pointer to the current place (team/channel/thread) that the user is in, can be null if not in any place
    bool logged_in = false;
};

class Connexion {
    public:
        Connexion() = default;
        ~Connexion();

        std::shared_ptr<UserSession> session;
        bool logged_in = false; //if false, it means that UserSession can be safely overwritten
        int connected_count = 0;

        std::string username;//delete this

        std::string cmd_buffer;//accumulate partial reads until CRLF ? (dunno if needed, might keep doing it the old way)
        int control_fd = -1;

        //have a list of all the teams that the user belongs to

        void send_reply(int code, const std::string& message);
        //void reset_data_state();
        bool is_logged_in();
        //bool prepare_send(); //check if the client is logged in and cecks if client is logged in

};
#endif
