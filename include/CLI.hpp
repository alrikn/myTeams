/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** CLI
*/

#ifndef INCLUDED_CLI_HPP
    #define INCLUDED_CLI_HPP

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>

struct Line {
    std::string raw;
    //std::string command;
    std::vector<std::string> args;
};

struct Response {
    int code = 0;
    int line_num = 0; //some response codes have many lines
    std::vector<Line> lines;
};

Response parse_response(const std::string &line);

using Handler = std::function<void(const Response& response)>;

//main thing for handling all of the funcs
void handle_response(const Response &res);
void init_response_handlers();


//success functions
void default_success_response(const Response& res);
void login_success(const Response& res);
void logout_success(const Response& res);
void users_display(const Response& res);
void user_display(const Response& res);
void send_success(const Response& res);
void messages_display(const Response& res);
void subscribe_success(const Response& res);
//void subscribed_display(const Response& res);
void subscribed_teams_display(const Response& res);
void subscribed_users_display(const Response& res);
void unsubscribe_success(const Response& res);
void use_success(const Response& res);
void team_created(const Response& res);
void channel_created(const Response& res);
void thread_created(const Response& res);
void reply_created(const Response& res);
void teams_display(const Response& res);
void channels_display(const Response& res);
void threads_display(const Response& res);
void replies_display(const Response& res);
void info_user_display(const Response& res);
void info_team_display(const Response& res);
void info_channel_display(const Response& res);
void info_thread_display(const Response& res);
void private_message_recv(const Response& res);
void thread_reply_created(const Response& res);
void team_created_event(const Response& res);
void channel_created_event(const Response& res);
void thread_created_event(const Response& res);

//error functions
void failure(const Response& res);
void unknown_user(const Response& res);
void needs_login(const Response& res);
void invalid_command(const Response& res);
void invalid_arguments(const Response& res);
void already_exist(const Response& res);
void unknown_team(const Response& res);
void unknown_channel(const Response& res);
void unknown_thread(const Response& res);
void unknown_message(const Response& res);
void command_not_implemented(const Response& res);

#endif
