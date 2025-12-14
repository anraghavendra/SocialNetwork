#ifndef NETWORK_H
#define NETWORK_H

#include <vector>
#include <string>
#include "user.h"
#include "post.h"

class Network {
public:
    //pre: none
    //post: Creates an empty Network
    Network();

    //pre: none
    //post: returns a pointer to User with given id
    User *getUser(int id);

    //pre: User pointer is not null
    //post: Adds the given user to users_
    void addUser(User*);

    //pre: s1 and s2 are formatted correctly: <first_name> <last_name>
    //post: adds a friend connection between users with given names
    int addConnection(std::string s1, std::string s2);

    //pre: s1 and s2 are formatted correctly: <first_name> <last_name>
    //post: removes a friend connection between users with given names
    int deleteConnection(std::string s1, std::string s2);

    //pre: s1 and s2 are formatted correctly: <first_name> <last_name>
    //post: removes a friend connection between users with given names
    int getId(std::string name);

    //pre: none
    //post: returns number of users in the Network
    int numUsers();

    //pre: none
    //post: reads user data from fname and adds given users to users_
    void readUsers(const char* fname);

    //pre: none
    //post: writes all user data to fname
    void writeUsers(const char* fname);

    //pre: from and to are valid id's
    //post: vector containing the shortest path of id's from from -> to
    std::vector<int> shortestPath(int from, int to);

    //pre: from is a valid id, distance >= 0
    //post: Path to a user, if exists, with distance equal to distance from from is returned.
    std::vector<int> distanceUser(int from, int &to, int distance);

    //pre: who is a valid user id
    //returns list of suggested friends to who based on score determined by how many mutual friends they have, and updates score to the maximum
    std::vector<int> suggestFriends(int who, int& score);

    //pre: none
    //post: returns list of connected components of the network
    std::vector<std::vector<int>> groups();

    void addPost(Post* post);

    std::vector<Post*> getPosts(int id);

    std::string postDisplayString(Post* post);

    std::string getPostsString(int profileId, int howMany);

    std::vector<Post*> getPostsVector(int profileId, int howMany);

    int readPosts(char *fname);

    int writePosts(char *fname);

    std::vector<User *> getMutuals(User* a, User *);

private:
    std::vector<User*> users_;
    std::vector<std::vector<Post*>> posts_;
    int curMessageId;
};

#endif
