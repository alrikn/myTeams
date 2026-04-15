/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** Environnment
*/

#include "Environment.hpp"
#include <algorithm>


APlace::APlace(TYPE type, std::string name, std::string description, std::string author_uuid, time_t timestamp)
    : name(name), description(description), type(type), timestamp(timestamp), author_uuid(author_uuid)
{
    uuid_generate(uuid);
    char uuid_buf[37]; // 36 chars + null terminator
    uuid_unparse(uuid, uuid_buf);
    uuid_str = uuid_buf;
}

TYPE APlace::get_type() const
{
    return type;
}

std::string APlace::get_uuid_str() const
{
    return uuid_str;
}

void APlace::set_uuid_str(const std::string& uuid_str)
{
    this->uuid_str = uuid_str;
    uuid_parse(uuid_str.c_str(), this->uuid);
}

bool APlace::append_uuid(const std::string& uuid_str)
{
    sub_uuids.push_back(uuid_str);
    return true;
}

std::vector<std::string> APlace::get_sub_uuids() const
{
    return sub_uuids;
}

std::vector<std::shared_ptr<IPlace>> APlace::get_sub_places() const
{
    return sub_places;
}

bool APlace::append_sub_places(std::shared_ptr<IPlace> sub_place)
{
    TYPE sub_type = sub_place->get_type();
    const std::string child_uuid = sub_place->get_uuid_str();

    if (sub_type -1 != type) { //if the sub place is not one level bellow the current place, then we return false
        return false;
    }

    if (std::find(sub_uuids.begin(), sub_uuids.end(), child_uuid) != sub_uuids.end())
        return true;

    sub_places.push_back(sub_place);
    sub_uuids.push_back(child_uuid);
    return true;
}

bool APlace::link_sub_place_runtime(std::shared_ptr<IPlace> sub_place)
{
    TYPE sub_type = sub_place->get_type();
    const std::string child_uuid = sub_place->get_uuid_str();

    if (sub_type - 1 != type)
        return false;

    auto it = std::find_if(sub_places.begin(), sub_places.end(),
        [&](const std::shared_ptr<IPlace> &existing) {
            return existing && existing->get_uuid_str() == child_uuid;
        });
    if (it != sub_places.end())
        return true;

    sub_places.push_back(sub_place);
    return true;
}

bool APlace::append_message(const Message& message)
{
    return false; //only threads can have messages, so for teams and channels we return false
}

std::vector<Message> APlace::get_messages() const
{
    return {}; //only threads can have messages, so for teams and channels we return empty vector
}

std::string APlace::get_name() const
{
    return name;
}

std::string APlace::get_description() const
{
    return description;
}

time_t APlace::get_timestamp() const
{
    return timestamp;
}

void APlace::set_timestamp(time_t timestamp)
{
    this->timestamp = timestamp;
}

void APlace::set_author_uuid(const std::string& author_uuid)
{
    this->author_uuid = author_uuid;
}

std::string APlace::get_author_uuid() const
{
    return author_uuid;
}

/////////////////////////////////////////////////////////////
//thats it for the Aplace, now for the sub classes
/////////////////////////////////////////////////////////////

bool Thread::append_message(const Message& message)
{
    comments.push_back(message);
    return true;
}

std::vector<Message> Thread::get_messages() const
{
    return comments;
}




