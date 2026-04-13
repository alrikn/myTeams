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

void Command::handle_SEND()
{
    std::istringstream iss(arg);
    std::string receiver_name;
    std::getline(iss, receiver_name, ' '); //get the first word as the receiver name
    std::string message_body;
    std::getline(iss, message_body); //get the rest of the line as the message body

    Client &receiver = server->get_or_create_user_by_name(receiver_name);
    PrivateMessage pm;
    uuid_unparse(client->uuid, pm.sender_uuid.data());
    uuid_unparse(receiver.uuid, pm.receiver_uuid.data());
    pm.body = message_body;
    pm.timestamp = std::time(nullptr);
    server->_private_messages.push_back(pm);

    server_event_private_message_sended(pm.sender_uuid.data(), pm.receiver_uuid.data(), pm.body.c_str());
    client->send_reply(client->control_fd, 200, "Message sent to " + receiver_name + ".");

receiver_store:
    for (auto &pair : receiver.private_messages) {
        if (pair.first == pm.sender_uuid) {
            pair.second.push_back(pm);
            goto sender_store;
        }
    }
    //if can't find it then create a new entry for this sender
    receiver.private_messages[pm.sender_uuid] = std::vector<PrivateMessage>{pm};
sender_store:
    for (auto &pair : client->private_messages) {
        if (pair.first == pm.receiver_uuid) {
            pair.second.push_back(pm);
            continue;
        }
    }
    //if can't find it then create a new entry for this receiver
    client->private_messages[pm.receiver_uuid] = std::vector<PrivateMessage>{pm};

}