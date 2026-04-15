/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** Environment
*/

#ifndef INCLUDED_ENVIRONMENT_HPP
    #define INCLUDED_ENVIRONMENT_HPP

#include <ctime>
#include <unordered_map>
#include <uuid/uuid.h>
#include <vector>
#include <string>
#include <netinet/in.h>
#include <memory>

//the smaller the num, the more up it is in the hiearchy
enum TYPE {
    TEAM = 1,
    CHANNEL = 2,
    THREAD = 3
};

class Message {
    public:
        std::string body;
        std::string author_uuid;
        time_t timestamp;

        Message(std::string body, std::string author_uuid, time_t timestamp) : body(body), author_uuid(author_uuid), timestamp(timestamp) {};
};

class IPlace {
    public:
        virtual ~IPlace() = default;
        virtual TYPE get_type() const = 0;
        virtual std::string get_uuid_str() const = 0;
        virtual void set_uuid_str(const std::string& uuid_str) = 0;
        virtual bool append_uuid(const std::string& uuid_str) = 0;
        virtual std::vector<std::string> get_sub_uuids() const = 0;
        virtual std::vector<std::shared_ptr<IPlace>> get_sub_places() const = 0;
        virtual bool append_sub_places(std::shared_ptr<IPlace> sub_place) = 0;
        virtual bool append_message(const Message& message) = 0; //will only do smth for threads, for teams and channels it will return false
        virtual std::vector<Message> get_messages() const = 0; //will only do smth for threads, for teams and channels it will return empty vector
        virtual std::string get_name() const = 0;
        virtual std::string get_description() const = 0;
        virtual time_t get_timestamp() const = 0; //for anything but threads, we don't care
        virtual void set_timestamp(time_t timestamp) = 0;
        virtual void set_author_uuid(const std::string& author_uuid) = 0;
        virtual std::string get_author_uuid() const = 0;
};

class APlace : public IPlace {
    protected:
        std::string name;
        std::string description;
        TYPE type;
        uuid_t uuid;
        std::string uuid_str;
        std::vector<std::string> sub_uuids; //list of all sub resource
        std::vector<std::shared_ptr<IPlace>> sub_places; //list of all sub resource as objects (for teams and channels it will be empty, for threads it will contain the comments as places with type COMMENT)
        time_t timestamp; //for threads, this is the creation time, for comments this is the comment time, for teams and channels we don't care
        std::string author_uuid; //for threads, this is the creator of the thread,
    public:
        APlace(TYPE type, std::string name, std::string description, std::string author_uuid, time_t timestamp);
        virtual ~APlace() = default;
        TYPE get_type() const override;
        virtual std::string get_uuid_str() const override;
        virtual void set_uuid_str(const std::string& uuid_str) override;
        virtual bool append_uuid(const std::string& uuid_str) override;
        virtual std::vector<std::string> get_sub_uuids() const override;
        virtual std::vector<std::shared_ptr<IPlace>> get_sub_places() const override;
        virtual bool append_sub_places(std::shared_ptr<IPlace> sub_place) override;
        bool link_sub_place_runtime(std::shared_ptr<IPlace> sub_place);
        virtual bool append_message(const Message& message) override; //will only do smth for threads, for teams and channels it will return false
        virtual std::vector<Message> get_messages() const override; //will only do smth for threads, for teams and channels it will return empty vector
        virtual std::string get_name() const override;
        virtual std::string get_description() const override;
        virtual time_t get_timestamp() const override;
        virtual void set_timestamp(time_t timestamp) override;
        virtual void set_author_uuid(const std::string& author_uuid) override;
        virtual std::string get_author_uuid() const override;
};

class Thread : public APlace {
    public:
        Thread(std::string name, std::string description, std::string author_uuid, time_t timestamp)
        : APlace(TYPE::THREAD, name, description, author_uuid, timestamp)
        {
        };
        std::vector<Message> comments; //list of all comments of the thread

        virtual bool append_message(const Message& message) override; //for threads, this will add the message to the comments vector and return true
        virtual std::vector<Message> get_messages() const override; //for threads, this will return the vector of messages (comments)
};

class Channel : public APlace {
    public:
        Channel(std::string name, std::string description, std::string author_uuid, time_t timestamp) : APlace(TYPE::CHANNEL, name, description, author_uuid, timestamp) {};
};

class Team : public APlace {
    public:
        Team(std::string name, std::string description, std::string author_uuid, time_t timestamp) : APlace(TYPE::TEAM, name, description, author_uuid, timestamp) {};
};

#endif
