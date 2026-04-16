/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** privatemessage
*/

#include "Command.hpp"

#include "ClientManager.hpp"
#include "Map.hpp"
#include "Parser.hpp"
#include "Server.hpp"
#include "ServerEvents.hpp"
extern "C" {
    #include "../../../../libs/myteams/logging_server.h"
}

//todo fix send so it takes a uuid to get a client instead of username
void handle_SEND(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (args.size() < 2) {
        client.send_reply(400, "Usage: /send <user_uuid> <message>");
        return;
    }

    std::string receiver_uuid = args[0];
    std::string message_body = args[1];
    for (size_t i = 2; i < args.size(); ++i)
        message_body += " " + args[i];

    std::shared_ptr<UserSession> receiver = server.find_user_by_uuid(receiver_uuid);
    if (!receiver) {
        client.send_reply(UNKNOWN_USER, receiver_uuid);
        return;
    }
    std::shared_ptr<UserSession> sender = server.find_user_by_uuid(client.session->uuid_str);
    PrivateMessage pm;
    pm.sender_uuid = sender->uuid_str;
    pm.receiver_uuid = receiver->uuid_str;
    pm.body = message_body;
    pm.timestamp = std::time(nullptr);
    server._private_messages.push_back(pm);

    server_event_private_message_sended(pm.sender_uuid.data(), pm.receiver_uuid.data(), pm.body.c_str());
    client.send_reply(SEND_SUCCESS, "Message sent to " + receiver_uuid + ".");

    dispatch_private_message_event(server, receiver->uuid_str, pm.sender_uuid, pm.body);

    receiver->private_messages[pm.sender_uuid].push_back(pm);
    sender->private_messages[pm.receiver_uuid].push_back(pm);

    // keep live socket sessions aligned with registry state
    client.session->private_messages = sender->private_messages;
    for (auto &[fd, other_client] : server._clients) {
        (void)fd;
        if (!other_client.logged_in)
            continue;
        if (other_client.session->uuid_str == receiver->uuid_str)
            other_client.session->private_messages = receiver->private_messages;
        if (other_client.session->uuid_str == sender->uuid_str)
            other_client.session->private_messages = sender->private_messages;
    }

}

void handle_MESSAGES(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (args.size() != 1) {
        client.send_reply(FAILURE, "MESSAGES command requires one user UUID.");
        return;
    }

    std::shared_ptr<UserSession> other_user = server.find_user_by_uuid(args[0]);
    if (!other_user) {
        client.send_reply(UNKNOWN_USER, args[0]);
        return;
    }

    std::string response;

    auto it = client.session->private_messages.find(other_user->uuid_str);
    if (it != client.session->private_messages.end()) {
        for (const auto &pm : it->second) {
            response += pm.sender_uuid + "|" + std::to_string(pm.timestamp) + "|" + pm.body + "\n";
        }
    }
    client.send_reply(MESSAGES_DISPLAY, response);
}
