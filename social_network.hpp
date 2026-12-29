#ifndef SOCIAL_NETWORK_HPP
#define SOCIAL_NETWORK_HPP

#include <string>
#include <unordered_map>
#include <vector>

#include "avl_tree.hpp"

// Undirected graph stored as adjacency lists. Each vertex is a user.
// Usernames and post contents are case-insensitive and kept in lowercase.
class SocialNetwork {
public:
    SocialNetwork() : clock(0) {}
    ~SocialNetwork();
    SocialNetwork(const SocialNetwork&) = delete;
    SocialNetwork& operator=(const SocialNetwork&) = delete;

    // These return false if the operation was not applied.
    bool addUser(const std::string& username);
    bool addFriend(const std::string& username1, const std::string& username2);
    bool addPost(const std::string& username, const std::string& content);

    bool hasUser(const std::string& username) const { return find(username) != nullptr; }

    std::vector<std::string> listFriends(const std::string& username) const;
    std::vector<std::string> suggestFriends(const std::string& username, int limit) const;
    int degreesOfSeparation(const std::string& username1, const std::string& username2) const;
    std::vector<std::string> latestPosts(const std::string& username, int limit) const;

private:
    struct User {
        std::string name;
        std::vector<User*> friends;
        AVLTree posts;
        explicit User(const std::string& n) : name(n) {}
    };

    std::unordered_map<std::string, User*> users;
    long long clock;  // increases with every post, so timestamps are unique

    User* find(const std::string& username) const;
    static bool areFriends(const User* a, const User* b);
};

#endif
