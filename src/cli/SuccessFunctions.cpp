/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** ResponseFunctions
*/

#include "CLI.hpp"
#include "Map.hpp"
extern "C" {
    #include "../libs/myteams/logging_client.h"
}

void default_success_response(const Response& res)
{
    for (const auto& line : res.lines) {
        std::cout << line.raw << std::endl;
    }
}

//format: user_uuid user_name
void login_success(const Response& res)
{
    std::string user_uuid = res.lines[0].args[0];
    std::string user_name = res.lines[0].args[1];

    client_event_logged_in(user_uuid.c_str(), user_name.c_str());
}

void logout_success(const Response& res)
{
    std::string user_uuid = res.lines[0].args[0];
    std::string user_name = res.lines[0].args[1];

    client_event_logged_out(user_uuid.c_str(), user_name.c_str());
}

void users_display(const Response& res)
{
    //std::cout << "Users list:" << std::endl;
    for (const auto& line : res.lines) {
        std::string user_uuid = line.args[0];
        std::string user_name = line.args[1];
        std::string user_status = line.args[2];
        //std::cout << "UUID: " << user_uuid << ", Name: " << user_name << ", Status: " << (user_status == "1" ? "Online" : "Offline") << std::endl;
        client_print_users(user_uuid.c_str(), user_name.c_str(), user_status == "1" ? 1 : 0);
    }
}

void user_display(const Response& res)
{
    std::string user_uuid = res.lines[0].args[0];
    std::string user_name = res.lines[0].args[1];
    std::string user_status = res.lines[0].args[2];

    client_print_user(user_uuid.c_str(), user_name.c_str(), user_status == "1" ? 1 : 0);
}

void send_success(const Response& res)
{
    std::cout << "Message successfuly sent:" << res.lines[0].raw << std::endl;
}

//format: sender_uuid message_timestamp message_body
void messages_display(const Response& res)
{
    for (const auto& line : res.lines) {
        std::string sender_uuid = line.args[0];
        std::string message_timestamp = line.args[1];
        std::string message_body = line.args[2];

        client_private_message_print_messages(sender_uuid.c_str(), std::stol(message_timestamp), message_body.c_str());
    }
}

//format: user_uuid team_uuid
void subscribe_success(const Response& res)
{
    std::string user_uuid = res.lines[0].args[0];
    std::string team_uuid = res.lines[0].args[1];

    client_print_subscribed(user_uuid.c_str(), team_uuid.c_str());
}

void subscribed_teams_display(const Response& res)
{
    for (const auto& line : res.lines) {
        std::string team_uuid = line.args[0];
        std::string team_name = line.args[1];
        std::string team_description = line.args[2];

        client_print_teams(team_uuid.c_str(), team_name.c_str(), team_description.c_str());
    }
}

void subscribed_users_display(const Response& res)
{
    printf("getting here\n");
    for (const auto& line : res.lines) {
        std::string user_uuid = line.args[0];
        std::string user_name = line.args[1];
        std::string user_status = line.args[2];

        client_print_users(user_uuid.c_str(), user_name.c_str(), user_status == "1" ? 1 : 0);
    }
}

void unsubscribe_success(const Response& res)
{
    std::string user_uuid = res.lines[0].args[0];
    std::string team_uuid = res.lines[0].args[1];

    client_print_unsubscribed(user_uuid.c_str(), team_uuid.c_str());
}

void use_success(const Response& res)
{
    std::cout << "Context changed successfully: " << res.lines[0].raw << std::endl;
}

void team_created(const Response& res)
{
    std::string team_uuid = res.lines[0].args[0];
    std::string team_name = res.lines[0].args[1];
    std::string team_description = res.lines[0].args[2];

    client_print_team_created(team_uuid.c_str(), team_name.c_str(), team_description.c_str());
}

void channel_created(const Response& res)
{
    std::string channel_uuid = res.lines[0].args[0];
    std::string channel_name = res.lines[0].args[1];
    std::string channel_description = res.lines[0].args[2];

    client_print_channel_created(channel_uuid.c_str(), channel_name.c_str(), channel_description.c_str());
}

void thread_created(const Response& res)
{
    std::string thread_uuid = res.lines[0].args[0];
    std::string user_uuid = res.lines[0].args[1];
    std::string thread_timestamp = res.lines[0].args[2];
    std::string thread_title = res.lines[0].args[3];
    std::string thread_body = res.lines[0].args[4];

    client_print_thread_created(thread_uuid.c_str(), user_uuid.c_str(), std::stol(thread_timestamp), thread_title.c_str(), thread_body.c_str());
}

void reply_created(const Response& res)
{
    std::string thread_uuid = res.lines[0].args[0];
    std::string user_uuid = res.lines[0].args[1];
    std::string reply_timestamp = res.lines[0].args[2];
    std::string reply_body = res.lines[0].args[3];

    client_print_reply_created(thread_uuid.c_str(), user_uuid.c_str(), std::stol(reply_timestamp), reply_body.c_str());
}

void teams_display(const Response& res)
{
    for (const auto& line : res.lines) {
        std::string team_uuid = line.args[0];
        std::string team_name = line.args[1];
        std::string team_description = line.args[2];

        client_print_teams(team_uuid.c_str(), team_name.c_str(), team_description.c_str());
    }
}

void channels_display(const Response& res)
{
    for (const auto& line : res.lines) {
        std::string channel_uuid = line.args[0];
        std::string channel_name = line.args[1];
        std::string channel_description = line.args[2];

        client_team_print_channels(channel_uuid.c_str(), channel_name.c_str(), channel_description.c_str());
    }
}

void threads_display(const Response& res)
{
    for (const auto& line : res.lines) {
        std::string thread_uuid = line.args[0];
        std::string user_uuid = line.args[1];
        std::string thread_timestamp = line.args[2];
        std::string thread_title = line.args[3];
        std::string thread_body = line.args[4];

        client_channel_print_threads(thread_uuid.c_str(), user_uuid.c_str(), std::stol(thread_timestamp), thread_title.c_str(), thread_body.c_str());
    }
}

void replies_display(const Response& res)
{
    for (const auto& line : res.lines) {
        std::string thread_uuid = line.args[0];
        std::string user_uuid = line.args[1];
        std::string reply_timestamp = line.args[2];
        std::string reply_body = line.args[3];

        client_thread_print_replies(thread_uuid.c_str(), user_uuid.c_str(), std::stol(reply_timestamp), reply_body.c_str());
    }
}

void info_user_display(const Response& res)
{
    std::string user_uuid = res.lines[0].args[0];
    std::string user_name = res.lines[0].args[1];
    std::string user_status = res.lines[0].args[2];

    client_print_user(user_uuid.c_str(), user_name.c_str(), user_status == "1" ? 1 : 0);
}

void info_team_display(const Response& res)
{
    std::string team_uuid = res.lines[0].args[0];
    std::string team_name = res.lines[0].args[1];
    std::string team_description = res.lines[0].args[2];

    client_print_team(team_uuid.c_str(), team_name.c_str(), team_description.c_str());
}

void info_channel_display(const Response& res)
{
    std::string channel_uuid = res.lines[0].args[0];
    std::string channel_name = res.lines[0].args[1];
    std::string channel_description = res.lines[0].args[2];

    client_print_channel(channel_uuid.c_str(), channel_name.c_str(), channel_description.c_str());
}

void info_thread_display(const Response& res)
{
    std::string thread_uuid = res.lines[0].args[0];
    std::string user_uuid = res.lines[0].args[1];
    std::string thread_timestamp = res.lines[0].args[2];
    std::string thread_title = res.lines[0].args[3];
    std::string thread_body = res.lines[0].args[4];

    client_print_thread(thread_uuid.c_str(), user_uuid.c_str(), std::stol(thread_timestamp), thread_title.c_str(), thread_body.c_str());
}

void private_message_recv(const Response& res)
{
    std::string sender_uuid = res.lines[0].args[0];
    std::string message_body = res.lines[0].args[1];

    client_event_private_message_received(sender_uuid.c_str(), message_body.c_str());
}

void thread_reply_created(const Response& res)
{
    std::string team_uuid = res.lines[0].args[0];
    std::string thread_uuid = res.lines[0].args[1];
    std::string user_uuid = res.lines[0].args[2];
    std::string reply_body = res.lines[0].args[3];

    client_event_thread_reply_received(team_uuid.c_str(), thread_uuid.c_str(), user_uuid.c_str(), reply_body.c_str());
}

void team_created_event(const Response& res)
{
    std::string team_uuid = res.lines[0].args[0];
    std::string team_name = res.lines[0].args[1];
    std::string team_description = res.lines[0].args[2];

    client_event_team_created(team_uuid.c_str(), team_name.c_str(), team_description.c_str());
}

void channel_created_event(const Response& res)
{
    std::string channel_uuid = res.lines[0].args[0];
    std::string channel_name = res.lines[0].args[1];
    std::string channel_description = res.lines[0].args[2];

    client_event_channel_created(channel_uuid.c_str(), channel_name.c_str(), channel_description.c_str());
}

void thread_created_event(const Response& res)
{
    std::string thread_uuid = res.lines[0].args[0];
    std::string user_uuid = res.lines[0].args[1];
    std::string thread_timestamp = res.lines[0].args[2];
    std::string thread_title = res.lines[0].args[3];
    std::string thread_body = res.lines[0].args[4];

    client_event_thread_created(thread_uuid.c_str(), user_uuid.c_str(), std::stol(thread_timestamp), thread_title.c_str(), thread_body.c_str());
}
