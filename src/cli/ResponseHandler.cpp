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
    response_handlers[SUBSCRIBED_DISPLAY] = subscribed_display;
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
}

void handle_response(const Response &res)
{
    auto it = response_handlers.find(res.code);
    if (res.line_num == 0) {
        std::cout << "Response code: " << res.code << ", no additional info." << std::endl;
        return;
    }
    std::cout << " raw = "<< res.code << " " << res.lines[0].raw << std::endl;
    std::cout << "parsed response: code = " << res.code << ", args_count = " << res.lines[0].args.size() << std::endl;
    //TODO: count the args before calling the handler to make sure the format is correct
    if (it != response_handlers.end()) {
        it->second(res);
    } else {
        std::cout << "Unknown response code: " << res.code << std::endl;
    }
}
