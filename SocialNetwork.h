#ifndef SOCIAL_NETWORK_H
#define SOCIAL_NETWORK_H
#include <string>
#include <vector>
#include <unordered_map>
#include <stack>
#include <utility>

class SocialNetwork {
    // Each key is a user; its vector holds that user's friends.
    std::unordered_map<std::string, std::vector<std::string>> friends;
    struct Change { std::string a, b; bool added; };
    std::stack<Change> history;
    bool changeFriendship(const std::string& a, const std::string& b,
                          bool add, bool remember);
public:
    bool addUser(const std::string& name);
    bool hasUser(const std::string& name) const;
    bool areFriends(const std::string& a, const std::string& b) const;
    bool addFriend(const std::string& a, const std::string& b);
    bool removeFriend(const std::string& a, const std::string& b);
    bool undo();
    std::vector<std::string> users() const;
    std::vector<std::string> getFriends(const std::string& name) const;
    std::vector<std::string> mutual(const std::string& a, const std::string& b) const;
    std::vector<std::string> shortestPath(const std::string& a, const std::string& b) const;
    std::vector<std::pair<std::string,int>> suggestions(const std::string& name) const;
    std::vector<std::vector<std::string>> groups() const;
    void loadSample();
};
#endif
