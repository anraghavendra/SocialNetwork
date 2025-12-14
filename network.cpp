#include "network.h"
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <queue>
#include <algorithm>
#include <stack>
#include <iostream>

Network::Network() {
    users_ = {};
    curMessageId = 0;
}

User* Network::getUser(int id) {

    for (User* user : users_) {
        if(user->getId() == id) {
            return user;
        }
    }

    return nullptr;
}

void Network::addUser(User* user) {
    users_.push_back(user);
}

int Network::addConnection(std::string s1, std::string s2) {
    User* user1 = nullptr;
    User* user2 = nullptr;

    for(User *user : users_) {
        if (user->getName() == s1) {
            user1 = user;
        } else if (user->getName() == s2) {
            user2 = user;
        }

        if (user1 && user2) break; //both users found
    }

    if (user1 != nullptr && user2 != nullptr) {
        user1->addFriend(user2->getId());
        user2->addFriend(user1->getId());
        return 0;
    }

    return -1;
}

int Network::deleteConnection(std::string s1, std::string s2) {
    User* user1 = nullptr;
    User* user2 = nullptr;

    for(User *user : users_) {
        if (user->getName() == s1) {
            user1 = user;
        } else if (user->getName() == s2) {
            user2 = user;
        }

        if (user1 && user2) break; //both users found
    }

    if (user1 != nullptr && user2 != nullptr) {
        user1->deleteFriend(user2->getId());
        user2->deleteFriend(user1->getId());
        return 0;
    }

    return -1;
}

int Network::getId(std::string name) {
    for(User* user : users_) {
        if(user->getName() == name) {
            return user->getId();
        }
    }

    return -1;
}

int Network::numUsers() {
    return users_.size();
}

void Network::readUsers(const char* fname) {
    std::ifstream fin(fname);
    if(!fin.is_open()) {
        throw std::runtime_error(std::string("Error: Could not open file"));
        return;
    }

    //first line in file contains number of users
    int num_users;
    fin >> num_users;
    fin.ignore();

    //repeat for every user
    for (int i = 0; i < num_users; ++i) {
        int id, year, zip, friendID;
        std::string firstName, lastName, name, friendLine;
        std::set<int> friends;

        //extract id
        fin >> id;
        fin.ignore();

        //extract name
        fin >> firstName >> lastName;
        fin.ignore();
        name = firstName + " " + lastName;

        //extract birth year
        fin >> year;
        fin.ignore();

        //extract zip code
        fin >> zip;
        fin.ignore();

        //keep reading friend id's while they exist
        std::getline(fin, friendLine);
        std::stringstream ss(friendLine);
        while (ss >> friendID) {
            friends.insert(friendID);
        }

        //create and add new user with extracted information
        users_.push_back(new User(id, name, year, zip, friends));
    }

    fin.close();
}

void Network::writeUsers(const char* fname) {
    std::ofstream fout(fname);
    if(!fout.is_open()) {
        throw std::runtime_error(std::string("Error: Could not open file"));
        return;
    }

    //write number of users to first line
    fout << users_.size() << std::endl;

    //repeat for every user
    for(User* user : users_) {
        fout << user->getId() << std::endl;
        fout << "\t" << user->getName() << std::endl;
        fout << "\t" << user->getYear() << std::endl;
        fout << "\t" << user->getZip() << std::endl;

        //write friend id's while they exist
        fout << "\t";
        int count = 0;
        for(int friendID : user->getFriends()) {
            fout << friendID;

            //ensure last friend id has no trailing space
            if(++count < user->getFriends().size()) {
                fout << " ";
            }
        }

        fout << std::endl;
    }

    fout.close();
}

std::vector<int> Network::shortestPath(int from, int to) {
    //BFS implementation

    int n = numUsers();

    std::queue<int> q;
    std::vector<bool> visited(n, false);
    std::vector<int> prev(n, -1);

    visited[from] = true;
    q.push(from);

    while(!q.empty()) {
        int cur = q.front();
        q.pop();

        if (cur == to) break;

        for (int friendID : users_[cur]->getFriends()) {
            if(!visited[friendID]) {
                prev[friendID] = cur;
                visited[friendID] = true;
                q.push(friendID);
            }
        }
    }

    std::vector<int> path;

    //Build and reverse saved path for output
    if(visited[to]) {
        int cur = to;
        while(cur != -1) {
            path.push_back(cur);
            cur = prev[cur];
        }

        std::reverse(path.begin(), path.end());
    }


    return path;
}

std::vector<int> Network::distanceUser(int from, int &to, int distance) {
    //BFS implementation

    int n = numUsers();

    std::queue<int> q;
    std::vector<bool> visited(n, false);
    std::vector<int> dist(n, -1);
    std::vector<int> prev(n, -1);

    bool found = false;

    dist[from] = 0;
    visited[from] = true;
    q.push(from);

    while(!q.empty()) {
        int cur = q.front();
        q.pop();

        if(dist[cur] == distance) {
            to = cur;
            found = true;
            break;
        }

        for(int friendID : users_[cur]->getFriends()) {
            if(!visited[friendID]) {
                dist[friendID] = dist[cur] + 1;
                prev[friendID] = cur;
                visited[friendID] = true;
                q.push(friendID);
            }
        }
    }

    std::vector<int> path;

    //Build and reverse saved path for output
    if(found) {
        int cur = to;
        while(cur != -1) {
            path.push_back(cur);
            cur = prev[cur];
        }

        std::reverse(path.begin(), path.end());
    } else {
        to = -1;
    }

    return path;
}


std::vector<int> Network::suggestFriends(int who, int& score) {
    int n = numUsers();

    std::set<int>& whoFriends = getUser(who)->getFriends();

    //Mark all friends of who as a friend for easier checking
    std::vector<bool> isFriend(n, false);
    for (int friendID : whoFriends) {
        isFriend[friendID] = true;
    }
    isFriend[who] = true;

    std::vector<int> numMutual(n, 0);

    score = 0;
    for (int friendID : whoFriends) {

        //get friends of current friend of who
        std::set<int>& curFriends = getUser(friendID)->getFriends();
        for (int candidate : curFriends) {
            if (isFriend[candidate]) continue;

            //count number of mutual friends and adjust score accordingly
            int count = numMutual[candidate] + 1;
            numMutual[candidate] = count;

            if(count > score) {
                score = count;
            }
        }
    }

    std::vector<int> out;
    //build output vector containing only non-friends of who with target score
    if (score > 0) {
        for (int id = 0; id < n; id++) {
            if ((!isFriend[id]) && (numMutual[id] == score)) {
                out.push_back(id);
            }
        }
    }

    return out;
}

std::vector<std::vector<int>> Network::groups() {
    int n = numUsers();

    std::vector<std::vector<int>> all;
    std::vector<bool> visited(n, false);

    for (int i = 0; i < n; i++) { //Run DFS from every unvisited user
        if (visited[i]) continue;

        //DFS
        std::vector<int> group;
        std::stack<int> st;
        st.push(i);
        visited[i] = true;

        while (!st.empty()) {
            int cur = st.top();
            st.pop();
            group.push_back(cur);

            for (int friendID : users_[cur]->getFriends()) {
                if (!visited[friendID]) {
                    visited[friendID] = true;
                    st.push(friendID);
                }
            }
        }

        all.push_back(group); //save completed component
    }

    return all;
}

void Network::addPost(Post* post) {
    int profileId = post->getProfileId();

    if (profileId >= posts_.size()) {
        posts_.resize(profileId + 1); //allocate memory on heap for new post
    }

    if(post->getMessageId() == -1) {
        post->setMessageId(curMessageId++); //update global message id
    } else if(curMessageId <= post->getMessageId()) { //use given message id if post already has one
        curMessageId = post->getMessageId() + 1;
    }

    posts_[profileId].push_back(post);
}

std::vector<Post*> Network::getPosts(int id) {
    return posts_[id];
}

std::string Network::postDisplayString(Post* post) {
    return users_[post->getAuthorId()]->getName() + " wrote: " + post->toString();
}

std::string Network::getPostsString(int profileId, int howMany) {
    auto& userPosts = posts_[profileId];
    int n = userPosts.size();

    if(n == 0 || howMany <= 0) return "";

    std::string out;
    int count = 0;
    while(n > 0 && count < howMany) { //iterate from end of user's posts vector to get most recent posts
        Post* post = userPosts[n - 1];
        out += postDisplayString(post);
        ++count;
        --n;

        if(n > 0 && count < howMany) { //add lines between posts
            out += "\n\n";
        }
    }

    return out;
}

std::vector<Post*> Network::getPostsVector(int profileId, int howMany) {
    std::vector<Post*> userPosts = posts_[profileId];
    std::vector<Post*> out;
    if (howMany > userPosts.size()) {
        howMany = userPosts.size();
    }

    for(int i = 0; i < howMany; i++) {
        out.push_back(userPosts.back());
        userPosts.pop_back();
    }

    std::reverse(out.begin(), out.end());

    return out;
}

int Network::readPosts(char *fname) {
    std::ifstream fin(fname);
    if(!fin.is_open()) {
        return -1;
    }

    //first line in file contains number of posts
    int num_posts;
    fin >> num_posts;
    fin.ignore();

    //repeat for every post
    for (int i = 0; i < num_posts; ++i) {
        int messageId, profileId, authorId, likes;
        std::string message, url;
        std::set<int> friends;

        //extract message id
        fin >> messageId;
        fin.ignore();

        //extract message and remove tabs
        std::getline(fin, message);
        if(message[0] == '\t') {
            message.erase(0,1);
        }

        //extract profile id
        fin >> profileId;
        fin.ignore();

        //extract author id
        fin >> authorId;
        fin.ignore();

        //extract likes
        fin >> likes;
        fin.ignore();

        //extract url
        Post* post;
        std::getline(fin, url);
        if(url == "") { //regular Post object if url is empty
            post = new Post(profileId, authorId, message, likes);
        } else { //link post object otherwise
            if(url[0] == '\t') { //remove tab
                url.erase(0,1);
            }
            post = new LinkPost(profileId, authorId, message, likes, url);
        }

        post->setMessageId(messageId);

        addPost(post);
    }

    fin.close();

    return 0;
}


static bool comparePostsByMessageId(Post* a, Post* b) {
    return a->getMessageId() < b->getMessageId();
}


int Network::writePosts(char *fname) {
    std::ofstream fout(fname);
    if(!fout.is_open()) {
        return -1;
    }

    std::vector<Post*> all;

    //create a vector containing all posts
    for(int i = 0; i < posts_.size(); ++i) {
        auto& userPosts = posts_[i];
        for(int j = 0; j < userPosts.size(); ++j) {
            all.push_back(userPosts[j]);
        }
    }

    //sort vector of all posts by message id
    std::sort(all.begin(), all.end(), comparePostsByMessageId);



    //write number of posts to first line
    fout << all.size() << std::endl;

    //repeat for every post
    for(Post* post : all) {
        //write information to file in given format
        fout << post->getMessageId() << std::endl;
        fout << "\t" << post->getMessage() << std::endl;
        fout << "\t" << post->getProfileId() << std::endl;
        fout << "\t" << post->getAuthorId() << std::endl;
        fout << "\t" << post->getLikes() << std::endl;

        std::string url = post->getURL();
        if(url != "") {
            fout << "\t" << url;
        }

        fout << std::endl;
    }

    fout.close();

    return 0;
}

std::vector<User *> Network::getMutuals(User* a, User *b) {
    std::set<int> a_friends = a->getFriends();
    std::set<int> b_friends = b->getFriends();
    std::set<int> mutuals;
    std::set_intersection(a_friends.begin(), a_friends.end(), b_friends.begin(), b_friends.end(), std::inserter(mutuals, mutuals.begin()));

    std::vector<User *> out;

    for (int id : mutuals) {
        out.push_back(getUser(id));
    }

    return out;
}

