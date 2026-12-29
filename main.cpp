#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "social_network.hpp"

// Results go to stdout and errors to stderr, so the output stays clean.
static void error(const std::string& message) { std::cerr << "Error: " << message << "\n"; }

static void print(const std::vector<std::string>& lines) {
    for (const std::string& line : lines) std::cout << line << "\n";
}

static bool requireUser(const SocialNetwork& network, const std::string& name) {
    if (network.hasUser(name)) return true;
    error("user '" + name + "' does not exist");
    return false;
}

// Reads text between the first and last double quote of the remaining input.
static bool readQuoted(std::istringstream& in, std::string& content) {
    std::string rest;
    std::getline(in, rest);
    size_t first = rest.find('"');
    size_t last = rest.rfind('"');
    if (first == std::string::npos || first == last) return false;
    content = rest.substr(first + 1, last - first - 1);
    return true;
}

// Returns false if the line does not match any command.
static bool execute(SocialNetwork& network, const std::string& line) {
    std::istringstream in(line);
    std::string verb, object, a, b;
    int n;
    in >> verb >> object;

    if (verb == "ADD" && object == "USER") {
        if (!(in >> a)) return false;
        if (!network.addUser(a)) error("user '" + a + "' already exists");
    } else if (verb == "ADD" && object == "FRIEND") {
        if (!(in >> a >> b)) return false;
        if (requireUser(network, a) && requireUser(network, b) && !network.addFriend(a, b))
            error("'" + a + "' and '" + b + "' are the same user or already friends");
    } else if (verb == "ADD" && object == "POST") {
        if (!(in >> a) || !readQuoted(in, b)) return false;
        if (requireUser(network, a)) network.addPost(a, b);
    } else if (verb == "LIST" && object == "FRIENDS") {
        if (!(in >> a)) return false;
        if (requireUser(network, a)) print(network.listFriends(a));
    } else if (verb == "SUGGEST" && object == "FRIENDS") {
        if (!(in >> a >> n) || n < 0) return false;
        if (requireUser(network, a)) print(network.suggestFriends(a, n));
    } else if (verb == "DEGREES" && object == "OF") {
        std::string separation;
        if (!(in >> separation >> a >> b) || separation != "SEPARATION") return false;
        if (requireUser(network, a) && requireUser(network, b))
            std::cout << network.degreesOfSeparation(a, b) << "\n";
    } else if (verb == "OUTPUT" && object == "POSTS") {
        if (!(in >> a >> n) || n < -1) return false;
        if (requireUser(network, a)) print(network.latestPosts(a, n));
    } else {
        return false;
    }
    return true;
}

int main() {
    SocialNetwork network;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
        if (!execute(network, line)) error("invalid command: " + line);
        std::cout.flush();
    }
    return 0;
}
