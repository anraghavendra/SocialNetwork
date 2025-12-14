#include "user.h"

User::User() {
    id_ = -1;
    name_ = "";
    year_ = -1;
    zip_ = -1;
    friends_ = {};
}

User::User(int id, std::string name, int year, int zip, std::set<int> friends) {
    id_ = id;
    name_ = name;
    year_ = year;
    zip_ = zip;
    friends_ = friends;
    bio_ = "Hello, my name is " + name + "!";
}

void User::addFriend(int id) {
    friends_.insert(id);
}

void User::deleteFriend(int id) {
    friends_.erase(id);
}

int User::getId() {
    return id_;
}

std::string User::getName() {
    return name_;
}

int User::getYear() {
    return year_;
}

int User::getZip() {
    return zip_;
}

std::set<int>& User::getFriends() {
    return friends_;
}

std::string User::getBio() {
    return bio_;
}
