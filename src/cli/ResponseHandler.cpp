/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** ResponseHandler
*/

#include "CLI.hpp"
#include "Map.hpp"
extern "C" {
    #include "../libs/myteams/logging_client.h"
}

std::unordered_map<int, Handler> response_handlers;

void init_response_handlers()
{
    response_handlers[DEFAULT_SUCCESS] = default_success_response;
    response_handlers[LOGIN_SUCCESS] = login_success;
    response_handlers[LOGOUT_SUCCESS] = logout_success;
    response_handlers[USERS_DISPLAY] = users_display;
    response_handlers[USER_DISPLAY] = user_display;
    response_handlers[SEND_SUCCESS] = send_success;
    response_handlers[MESSAGES_DISPLAY] = messages_display;
    response_handlers[SUBSCRIBE_SUCCESS] = subscribe_success;
    response_handlers[SUBSCRIBED_TEAMS_DISPLAY] = subscribed_teams_display;
    response_handlers[SUBSCRIBED_USERS_DISPLAY] = subscribed_users_display;
    response_handlers[UNSUBSCRIBE_SUCCESS] = unsubscribe_success;
    response_handlers[USE_SUCCESS] = use_success;
    response_handlers[TEAM_CREATED] = team_created;
    response_handlers[CHANNEL_CREATED] = channel_created;
    response_handlers[THREAD_CREATED] = thread_created;
    response_handlers[REPLY_CREATED] = reply_created;
    response_handlers[TEAMS_DISPLAY] = teams_display;
    response_handlers[CHANNELS_DISPLAY] = channels_display;
    response_handlers[THREADS_DISPLAY] = threads_display;
    response_handlers[REPLIES_DISPLAY] = replies_display;
    response_handlers[INFO_USER_DISPLAY] = info_user_display;
    response_handlers[INFO_TEAM_DISPLAY] = info_team_display;
    response_handlers[INFO_CHANNEL_DISPLAY] = info_channel_display;
    response_handlers[INFO_THREAD_DISPLAY] = info_thread_display;
    response_handlers[EVENT_PRIV_MESSAGE_RECV] = private_message_recv;
    response_handlers[EVENT_THREAD_REPLY_CREATED] = thread_reply_created;
    response_handlers[EVENT_TEAM_CREATED] = team_created_event;
    response_handlers[EVENT_CHANNEL_CREATED] = channel_created_event;
    response_handlers[EVENT_THREAD_CREATED] = thread_created_event;
    //errors
    response_handlers[FAILURE] = failure;
    response_handlers[UNKNOWN_USER] = unknown_user;
    response_handlers[NEEDS_LOGIN] = needs_login;
    response_handlers[INVALID_COMMAND] = invalid_command;
    response_handlers[INVALID_ARGUMENTS] = invalid_arguments;
    response_handlers[ALREADY_EXIST] = already_exist;
    response_handlers[UNKNOWN_TEAM] = unknown_team;
    response_handlers[UNKNOWN_CHANNEL] = unknown_channel;
    response_handlers[UNKNOWN_THREAD] = unknown_thread;
    response_handlers[UNKNOWN_MESSAGE] = unknown_message;
    response_handlers[COMMAND_NOT_IMPLEMENTED] = command_not_implemented;
}

bool check_correct_arg_number(const Response& res)
{
    auto it = code_args_map.find(res.code);
    if (it == code_args_map.end()) {
        std::cout << "Unknown response code: " << res.code << std::endl;
        return false;
    }
    int expected_args = it->second;
    int i = 0;
    for (const auto& line : res.lines) {
        if (expected_args != -1 && line.args.size() != (size_t)expected_args) {
            std::cout << "Invalid number of arguments for response code " << res.code << " on line " << i << ": expected " << expected_args << ", got " << line.args.size() << std::endl;
            std::cout << "DEBUG123 Raw line: \"" << line.raw << "\"" << std::endl; //delete this when find da bug
            return false;
        }
        i++;
    }
    return true;
}

void handle_response(const Response &res)
{
    auto it = response_handlers.find(res.code);
    if (res.line_num == 0) {
        std::cout << "Response code: " << res.code << ", no additional info." << std::endl;
        return;
    }
    //std::cout << " raw = "<< res.code << " " << res.lines[0].raw << std::endl;
    //std::cout << "parsed response: code = " << res.code << ", args_count = " << res.lines[0].args.size() << std::endl;
    if (!check_correct_arg_number(res))
        return;
    if (it != response_handlers.end())
        it->second(res);
    else
        std::cout << "Unknown response code: " << res.code << std::endl;
}
