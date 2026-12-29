#include "social_network.hpp"

#include <algorithm>
#include <cctype>
#include <queue>
#include <utility>

static std::string toLower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

SocialNetwork::~SocialNetwork() {
    for (auto& entry : users) delete entry.second;
}

SocialNetwork::User* SocialNetwork::find(const std::string& username) const {
    auto it = users.find(toLower(username));
    return it == users.end() ? nullptr : it->second;
}

bool SocialNetwork::areFriends(const User* a, const User* b) {
    return std::find(a->friends.begin(), a->friends.end(), b) != a->friends.end();
}

bool SocialNetwork::addUser(const std::string& username) {
    if (find(username)) return false;
    std::string name = toLower(username);
    users[name] = new User(name);
    return true;
}

bool SocialNetwork::addFriend(const std::string& username1, const std::string& username2) {
    User* a = find(username1);
    User* b = find(username2);
    if (!a || !b || a == b || areFriends(a, b)) return false;
    a->friends.push_back(b);
    b->friends.push_back(a);
    return true;
}

bool SocialNetwork::addPost(const std::string& username, const std::string& content) {
    User* user = find(username);
    if (!user) return false;
    user->posts.insert(Post{toLower(content), clock++});
    return true;
}

std::vector<std::string> SocialNetwork::listFriends(const std::string& username) const {
    std::vector<std::string> names;
    const User* user = find(username);
    if (!user) return names;
    for (const User* f : user->friends) names.push_back(f->name);
    std::sort(names.begin(), names.end());
    return names;
}

std::vector<std::string> SocialNetwork::suggestFriends(const std::string& username, int limit) const {
    std::vector<std::string> names;
    const User* user = find(username);
    if (!user || limit <= 0) return names;

    // Each path user -> friend -> candidate is one mutual friend.
    std::unordered_map<const User*, int> mutual;
    for (const User* f : user->friends)
        for (const User* candidate : f->friends) mutual[candidate]++;

    mutual.erase(user);
    for (const User* f : user->friends) mutual.erase(f);

    std::vector<std::pair<int, std::string>> ranked;
    for (const auto& entry : mutual) ranked.push_back({-entry.second, entry.first->name});
    std::sort(ranked.begin(), ranked.end());  // most mutual friends first, then by name

    for (const auto& entry : ranked) {
        if (static_cast<int>(names.size()) == limit) break;
        names.push_back(entry.second);
    }
    return names;
}

int SocialNetwork::degreesOfSeparation(const std::string& username1, const std::string& username2) const {
    const User* source = find(username1);
    const User* target = find(username2);
    if (!source || !target) return -1;

    // Breadth-first search gives the shortest path in an unweighted graph.
    std::unordered_map<const User*, int> distance;
    std::queue<const User*> pending;
    distance[source] = 0;
    pending.push(source);

    while (!pending.empty()) {
        const User* current = pending.front();
        pending.pop();
        int d = distance[current];
        if (current == target) return d;
        for (const User* f : current->friends)
            if (distance.emplace(f, d + 1).second) pending.push(f);
    }
    return -1;
}

std::vector<std::string> SocialNetwork::latestPosts(const std::string& username, int limit) const {
    const User* user = find(username);
    if (!user) return {};
    return user->posts.latest(limit);
}
