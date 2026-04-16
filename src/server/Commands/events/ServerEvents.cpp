/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** ServerEvents
*/

#include "ServerEvents.hpp"

#include <algorithm>
#include <ctime>
#include <string>
#include "ClientManager.hpp"
#include "Map.hpp"
#include "Server.hpp"

namespace {

bool is_logged_member_of_team(const Connexion &client, const std::string &team_uuid)
{
    if (!client.logged_in)
        return false;

    for (const auto &team_ptr : client.session->teams) {
        if (!team_ptr)
            continue;
        if (team_ptr->get_uuid_str() == team_uuid)
            return true;
    }
    return false;
}

std::string find_team_uuid_for_channel(const Server &server, const std::string &channel_uuid)
{
    for (const auto &pair : server._teams_by_uuid) {
        const auto &team_ptr = pair.second;
        if (!team_ptr)
            continue;

        const auto sub_uuids = team_ptr->get_sub_uuids();
        if (std::find(sub_uuids.begin(), sub_uuids.end(), channel_uuid) != sub_uuids.end())
            return team_ptr->get_uuid_str();
    }
    return "";
}

std::string find_team_uuid_for_thread(const Server &server, const std::string &thread_uuid)
{
    for (const auto &team_pair : server._teams_by_uuid) {
        const auto &team_ptr = team_pair.second;
        if (!team_ptr)
            continue;

        for (const auto &channel_uuid : team_ptr->get_sub_uuids()) {
            auto channel_it = server._channels_by_uuid.find(channel_uuid);
            if (channel_it == server._channels_by_uuid.end())
                continue;

            const auto &channel_ptr = channel_it->second;
            if (!channel_ptr)
                continue;

            const auto thread_uuids = channel_ptr->get_sub_uuids();
            if (std::find(thread_uuids.begin(), thread_uuids.end(), thread_uuid) != thread_uuids.end())
                return team_ptr->get_uuid_str();
        }
    }
    return "";
}

void send_to_logged_members(
    Server &server,
    const std::string &team_uuid,
    int code,
    const std::string &payload)
{
    if (team_uuid.empty())
        return;

    for (auto &[fd, client] : server._clients) {
        (void)fd;
        if (!is_logged_member_of_team(client, team_uuid))
            continue;
        client.send_reply(code, payload);
    }
}

} // above the hekoer functoin are in the namespace

void dispatch_private_message_event(
    Server &server,
    const std::string &receiver_uuid,
    const std::string &sender_uuid,
    const std::string &message_body)
{
    const std::string payload = sender_uuid + "|" + message_body;

    for (auto &[fd, client] : server._clients) {
        (void)fd;
        if (!client.logged_in)
            continue;
        if (client.session->uuid_str != receiver_uuid)
            continue;
        client.send_reply(EVENT_PRIV_MESSAGE_RECV, payload);
    }
}

void dispatch_thread_reply_event(
    Server &server,
    const std::string &thread_uuid,
    const std::string &author_uuid,
    const std::string &reply_body)
{
    const std::string team_uuid = find_team_uuid_for_thread(server, thread_uuid);
    if (team_uuid.empty())
        return;

    const std::string payload = team_uuid + "|" + thread_uuid + "|" + author_uuid + "|" + reply_body;
    send_to_logged_members(server, team_uuid, EVENT_THREAD_REPLY_CREATED, payload);
}

void dispatch_team_created_event(
    Server &server,
    const std::string &creator_uuid,
    const std::string &team_uuid,
    const std::string &team_name,
    const std::string &team_description)
{
    const std::string payload = team_uuid + "|" + team_name + "|" + team_description;

    for (auto &[fd, client] : server._clients) {
        (void)fd;
        if (!client.logged_in)
            continue;
        if (client.session->uuid_str != creator_uuid)
            continue;
        client.send_reply(EVENT_TEAM_CREATED, payload);
    }
}

void dispatch_channel_created_event(
    Server &server,
    const std::string &team_uuid,
    const std::string &channel_uuid,
    const std::string &channel_name,
    const std::string &channel_description)
{
    const std::string payload = channel_uuid + "|" + channel_name + "|" + channel_description;
    send_to_logged_members(server, team_uuid, EVENT_CHANNEL_CREATED, payload);
}

void dispatch_thread_created_event(
    Server &server,
    const std::string &channel_uuid,
    const std::string &thread_uuid,
    const std::string &author_uuid,
    std::time_t timestamp,
    const std::string &thread_title,
    const std::string &thread_body)
{
    const std::string team_uuid = find_team_uuid_for_channel(server, channel_uuid);
    if (team_uuid.empty())
        return;

    const std::string payload = thread_uuid + "|" + author_uuid + "|" + std::to_string(timestamp)
        + "|" + thread_title + "|" + thread_body;

    send_to_logged_members(server, team_uuid, EVENT_THREAD_CREATED, payload);
}
