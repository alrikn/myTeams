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
void Command::handle_SEND()
{
    std::istringstream iss(arg);
    std::string receiver_uuid;
    std::getline(iss, receiver_uuid, ' '); //get the first word as the receiver name
    std::string message_body;
    std::getline(iss, message_body); //get the rest of the line as the message body

    UserSession *receiver = server->find_user_by_uuid(receiver_uuid);
    if (!receiver) {
        client->send_reply(client->control_fd, 404, "User not found.");
        return;
    }

    UserSession *sender = server->find_user_by_uuid(client->session.uuid_str);
    if (!sender) {
        client->send_reply(client->control_fd, 500, "Sender session not found.");
        return;
    }

    PrivateMessage pm;
    pm.sender_uuid = sender->uuid_str;
    pm.receiver_uuid = receiver->uuid_str;
    pm.body = message_body;
    pm.timestamp = std::time(nullptr);
    server->_private_messages.push_back(pm);

    server_event_private_message_sended(pm.sender_uuid.data(), pm.receiver_uuid.data(), pm.body.c_str());
    client->send_reply(client->control_fd, 200, "Message sent to " + receiver_uuid + ".");

    receiver->private_messages[pm.sender_uuid].push_back(pm);
    sender->private_messages[pm.receiver_uuid].push_back(pm);

    // Keep the live socket session aligned with registry state.
    client->session.private_messages = sender->private_messages;

}

void Command::handle_MESSAGES()
{
    std::string other_user_uuid = arg;
    UserSession *other_user = server->find_user_by_uuid(other_user_uuid);

    if (!other_user) {
        client->send_reply(client->control_fd, 404, "User not found.");
        return;
    }

    std::string response = "Messages with " + other_user->username + ":\n";
    auto it = client->session.private_messages.find(other_user_uuid);
    if (it != client->session.private_messages.end()) {
        for (const auto &pm : it->second) {
            response += "[" + std::to_string(pm.timestamp) + "] " + pm.body + "\n";
        }
    } else {
        response += "No messages exchanged.";
    }
    client->send_reply(client->control_fd, 200, response);
}