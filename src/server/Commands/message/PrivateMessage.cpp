/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** privatemessage
*/

#include "Command.hpp"

#include "ClientManager.hpp"
#include "Parser.hpp"
#include "Server.hpp"
extern "C" {
    #include "../../../../libs/myteams/logging_server.h"
}

//todo fix send so it takes a uuid to get a client instead of username
void handle_SEND(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (args.size() < 2) {
        client.send_reply(client.control_fd, 400, "Usage: /send <user_uuid> <message>");
        return;
    }

    std::string receiver_uuid = args[0];
    std::string message_body = args[1];
    for (size_t i = 2; i < args.size(); ++i)
        message_body += " " + args[i];

    UserSession *receiver = server.find_user_by_uuid(receiver_uuid);
    if (!receiver) {
        client.send_reply(client.control_fd, 404, "User not found.");
        return;
    }

    UserSession *sender = server.find_user_by_uuid(client.session.uuid_str);
    if (!sender) {
        client.send_reply(client.control_fd, 500, "Sender session not found.");
        return;
    }

    PrivateMessage pm;
    pm.sender_uuid = sender->uuid_str;
    pm.receiver_uuid = receiver->uuid_str;
    pm.body = message_body;
    pm.timestamp = std::time(nullptr);
    server._private_messages.push_back(pm);

    server_event_private_message_sended(pm.sender_uuid.data(), pm.receiver_uuid.data(), pm.body.c_str());
    client.send_reply(client.control_fd, 200, "Message sent to " + receiver_uuid + ".");

    receiver->private_messages[pm.sender_uuid].push_back(pm);
    sender->private_messages[pm.receiver_uuid].push_back(pm);

    // Keep the live socket session aligned with registry state.
    client.session.private_messages = sender->private_messages;

}

void handle_MESSAGES(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (args.empty()) {
        client.send_reply(client.control_fd, 400, "Usage: /messages <user_uuid>");
        return;
    }

    std::string other_user_uuid = args[0];
    UserSession *other_user = server.find_user_by_uuid(other_user_uuid);

    if (!other_user) {
        client.send_reply(client.control_fd, 404, "User not found.");
        return;
    }

    std::string response = "Messages with " + other_user->username + ":\n";
    auto it = client.session.private_messages.find(other_user_uuid);
    if (it != client.session.private_messages.end()) {
        for (const auto &pm : it->second) {
            response += "[" + std::to_string(pm.timestamp) + "] " + pm.body + "\n";
        }
    } else {
        response += "No messages exchanged.";
    }
    client.send_reply(client.control_fd, 200, response);
}