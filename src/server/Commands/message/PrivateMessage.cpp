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
    #include "../libs/myteams/logging_server.h"
}

//todo fix send so it takes a uuid to get a client instead of username
void Command::handle_SEND()
{
    std::istringstream iss(arg);
    std::string receiver_uuid;
    std::getline(iss, receiver_uuid, ' '); //get the first word as the receiver name
    std::string message_body;
    std::getline(iss, message_body); //get the rest of the line as the message body

    ClientSession *receiver = server->find_user_by_uuid(receiver_uuid);
    if (!receiver) {
        client->send_reply(client->control_fd, 404, "User not found.");
        return;
    }
    PrivateMessage pm;
    //uuid_unparse(client->session.uuid, pm.sender_uuid.data());
    //uuid_unparse(receiver->uuid, pm.receiver_uuid.data());
    pm.body = message_body;
    pm.timestamp = std::time(nullptr);
    server->_private_messages.push_back(pm);

    server_event_private_message_sended(pm.sender_uuid.data(), pm.receiver_uuid.data(), pm.body.c_str());
    client->send_reply(client->control_fd, 200, "Message sent to " + receiver_uuid + ".");

receiver_store:
    for (auto &pair : receiver->private_messages) {
        if (pair.first == pm.sender_uuid) {
            pair.second.push_back(pm);
            goto sender_store;
        }
    }
    //if can't find it then create a new entry for this sender
    receiver->private_messages[pm.sender_uuid] = std::vector<PrivateMessage>{pm};
sender_store:
    for (auto &pair : client->session.private_messages) {
        if (pair.first == pm.receiver_uuid) {
            pair.second.push_back(pm);
            continue;
        }
    }
    //if can't find it then create a new entry for this receiver
    client->session.private_messages[pm.receiver_uuid] = std::vector<PrivateMessage>{pm};

}

void Command::handle_MESSAGES()
{
    std::string other_user_name = arg;
    ClientSession &other_user = server->get_or_create_user_by_name(other_user_name);
    std::string response = "Messages with " + other_user_name + ":\n";
    std::string other_user_uuid;

    uuid_unparse(other_user.uuid, other_user_uuid.data());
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