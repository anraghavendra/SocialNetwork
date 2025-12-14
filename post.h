#ifndef POST_H
#define POST_H

#include <string>

class Post {
public:
    //pre: none
    //post: Creates an empty Post
    Post();

    //pre: none
    //post: Creates a post with given parameters
    Post(int profileId, int authorId, std::string message, int likes);

    //pre: none
    //post: returns post's message id
    int getMessageId();

    //pre: id is a valid id
    //post: sets post's message id to id
    void setMessageId(int id);

    //pre: none
    //post: returns poster's profile id
    int getProfileId();

    //pre: none
    //post: return's post's author's profile id
    int getAuthorId();

    //pre: none
    //post: returns message text of post
    std::string getMessage();

    //pre: none
    //post: returns number of likes of post
    int getLikes();

    //pre: none
    //post: returns url of post if it exists
    virtual std::string getURL();

    //pre: none
    //post: returns a string containing information about post
    virtual std::string toString();

    //pre: none
    //post: increments likes by 1
    void incrementLikes();

private:
    int messageId_;

    int profileId_;

    int authorId_;

    std::string message_;

    int likes_;
};

class LinkPost : public Post {
public:
    //pre: none
    //post: Creates an empty LinkPost
    LinkPost();

    //pre: none
    //post: Creates a LinkPost with given parameters
    LinkPost(int profileId, int authorId, std::string message, int likes, std::string url);

    //pre: none
    //post: Returns url of LinkPost
    std::string getURL();

    //pre: none
    //post: returns a string containing information about the link post
    std::string toString();

private:
    std::string url_;
};

#endif
