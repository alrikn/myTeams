/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** ServerEvents
*/

#ifndef INCLUDED_SERVER_EVENTS_HPP
    #define INCLUDED_SERVER_EVENTS_HPP

#include <ctime>
#include <string>

class Server;

void dispatch_private_message_event(Server &server, const std::string &receiver_uuid,
    const std::string &sender_uuid, const std::string &message_body);
void dispatch_thread_reply_event(Server &server, const std::string &thread_uuid,
    const std::string &author_uuid, const std::string &reply_body);
void dispatch_team_created_event(Server &server, const std::string &creator_uuid,
    const std::string &team_uuid, const std::string &team_name, const std::string &team_description);
void dispatch_channel_created_event(Server &server, const std::string &team_uuid,
    const std::string &channel_uuid, const std::string &channel_name, const std::string &channel_description);
void dispatch_thread_created_event(Server &server, const std::string &channel_uuid,
    const std::string &thread_uuid, const std::string &author_uuid, std::time_t timestamp, const std::string &thread_title, const std::string &thread_body);

#endif
