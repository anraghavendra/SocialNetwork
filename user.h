#ifndef USER_H
#define USER_H

#include <string>
#include <set>

class User {
public:
    //pre: none
    //post: Creates empty User and initializes member variables with placeholder values
    User();

    //pre: id, year, and zip >= 0
    //post: Creates User with given values
    User(int id, std::string name, int year, int zip, std::set<int> friends);

    //pre: none
    //post: Adds given id to friends_
    void addFriend(int id);

    //pre: none
    //post: Removes given id from friends_
    void deleteFriend(int id);

    //pre: none
    //post: returns User's id
    int getId();

    //pre: none
    //post: returns User's name
    std::string getName();

    //pre: none
    //post: returns User's birth year
    int getYear();

    //pre: none
    //post: returns User's zip code
    int getZip();

    //pre: none
    //post: Returns a reference to friends_
    std::set<int>& getFriends();

    //pre:none
    //post: returns User's bio
    std::string getBio();
private:
    int id_;
    std::string name_;
    int year_;
    int zip_;
    std::set<int> friends_;
    std::string bio_;
};

#endif
