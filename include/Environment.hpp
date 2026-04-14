/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** Environment
*/

#ifndef INCLUDED_ENVIRONMENT_HPP
    #define INCLUDED_ENVIRONMENT_HPP

#include "ClientManager.hpp"
#include <iostream>
#include <unordered_map>
#include <uuid/uuid.h>
#include <vector>
#include <string>
#include <netinet/in.h>

//the smaller the num, the more up it is in the hiearchy
enum TYPE {
    TEAM = 1,
    CHANNEL = 2,
    THREAD = 3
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
        virtual bool append_message(const std::string& message) = 0; //will only do smth for threads, for teams and channels it will return false
        virtual std::vector<std::string> get_messages() const = 0; //will only do smth for threads, for teams and channels it will return empty vector
        virtual std::string get_name() const = 0;
        virtual std::string get_description() const = 0;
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
    public:
        APlace(TYPE type, std::string name, std::string description);
        virtual ~APlace() = default;
        TYPE get_type() const override;
        virtual std::string get_uuid_str() const override;
        virtual void set_uuid_str(const std::string& uuid_str) override;
        virtual bool append_uuid(const std::string& uuid_str) override;
        virtual std::vector<std::string> get_sub_uuids() const override;
        virtual std::vector<std::shared_ptr<IPlace>> get_sub_places() const override;
        virtual bool append_sub_places(std::shared_ptr<IPlace> sub_place) override;
        virtual bool append_message(const std::string& message) override; //will only do smth for threads, for teams and channels it will return false
        virtual std::vector<std::string> get_messages() const override; //will only do smth for threads, for teams and channels it will return empty vector
        virtual std::string get_name() const override;
        virtual std::string get_description() const override;
};

class Thread : public APlace {
    public:
        Thread(std::string name, std::string description) : APlace(TYPE::THREAD, name, description) {};
        std::vector<std::string> comments; //list of all comments of the thread

        virtual bool append_message(const std::string& message) override; //for threads, this will add the message to the comments vector and return true
        virtual std::vector<std::string> get_messages() const override; //for threads, this will return the vector of messages (comments)
};

class Channel : public APlace {
    public:
        Channel(std::string name, std::string description) : APlace(TYPE::CHANNEL, name, description) {};
};

class Team : public APlace {
    public:
        Team(std::string name, std::string description) : APlace(TYPE::TEAM, name, description) {};
};

#endif
