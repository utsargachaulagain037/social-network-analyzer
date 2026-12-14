#include "SocialNetwork.h"
#include <algorithm>
#include <queue>
#include <unordered_set>
using namespace std;

bool SocialNetwork::hasUser(const string& name) const {
    return friends.find(name) != friends.end();
}
bool SocialNetwork::addUser(const string& name) {
    if (name.find_first_not_of(" \t\r\n") == string::npos || hasUser(name)) return false;
    friends[name] = {};
    return true;
}
bool SocialNetwork::areFriends(const string& a, const string& b) const {
    if (!hasUser(a) || !hasUser(b)) return false;
    const auto& list = friends.at(a);
    return find(list.begin(), list.end(), b) != list.end();
}
bool SocialNetwork::changeFriendship(const string& a, const string& b, bool add, bool remember) {
    if (!hasUser(a) || !hasUser(b) || a == b || areFriends(a,b) == add) return false;
    if (add) {
        friends[a].push_back(b);
        friends[b].push_back(a);
    } else {
        auto& first = friends[a];
        auto& second = friends[b];
        first.erase(find(first.begin(), first.end(), b));
        second.erase(find(second.begin(), second.end(), a));
    }
    if (remember) history.push({a,b,add});
    return true;
}
bool SocialNetwork::addFriend(const string& a, const string& b) {
    return changeFriendship(a,b,true,true);
}
bool SocialNetwork::removeFriend(const string& a, const string& b) {
    return changeFriendship(a,b,false,true);
}
bool SocialNetwork::undo() {
    if (history.empty()) return false;
    Change last = history.top();
    history.pop();
    return changeFriendship(last.a,last.b,!last.added,false);
}
vector<string> SocialNetwork::users() const {
    vector<string> result;
    for (const auto& entry : friends) result.push_back(entry.first);
    sort(result.begin(),result.end());
    return result;
}
vector<string> SocialNetwork::getFriends(const string& name) const {
    if (!hasUser(name)) return {};
    vector<string> result = friends.at(name);
    sort(result.begin(),result.end());
    return result;
}
vector<string> SocialNetwork::mutual(const string& a, const string& b) const {
    vector<string> result;
    if (!hasUser(a) || !hasUser(b)) return result;
    for (const string& person : getFriends(a))
        if (areFriends(b,person)) result.push_back(person);
    return result;
}
vector<string> SocialNetwork::shortestPath(const string& a, const string& b) const {
    if (!hasUser(a) || !hasUser(b)) return {};
    queue<string> waiting;
    unordered_map<string,string> parent; // Also records visited users.
    waiting.push(a);
    parent[a] = a;
    while (!waiting.empty()) {
        string current = waiting.front();
        waiting.pop();
        if (current == b) break;
        for (const string& next : getFriends(current)) {
            if (parent.find(next) == parent.end()) {
                parent[next] = current;
                waiting.push(next);
            }
        }
    }
    if (parent.find(b) == parent.end()) return {};
    vector<string> path;
    string current = b;
    while (current != a) {
        path.push_back(current);
        current = parent.at(current);
    }
    path.push_back(a);
    reverse(path.begin(),path.end());
    return path;
}
vector<pair<string,int>> SocialNetwork::suggestions(const string& name) const {
    vector<pair<string,int>> result;
    if (!hasUser(name)) return result;
    for (const string& candidate : users()) {
        if (candidate == name || areFriends(name,candidate)) continue;
        int count = static_cast<int>(mutual(name,candidate).size());
        if (count > 0) result.push_back({candidate,count});
    }
    // Selection sort: highest mutual count first; alphabetical ties.
    for (size_t i=0; i<result.size(); ++i) {
        size_t best = i;
        for (size_t j=i+1; j<result.size(); ++j) {
            if (result[j].second > result[best].second ||
                (result[j].second == result[best].second && result[j].first < result[best].first)) best = j;
        }
        swap(result[i],result[best]);
    }
    return result;
}
vector<vector<string>> SocialNetwork::groups() const {
    vector<vector<string>> result;
    unordered_set<string> visited;
    for (const string& start : users()) {
        if (visited.count(start)) continue;
        vector<string> group;
        queue<string> waiting;
        waiting.push(start);
        visited.insert(start);
        while (!waiting.empty()) {
            string current = waiting.front(); waiting.pop();
            group.push_back(current);
            for (const string& next : getFriends(current)) {
                if (!visited.count(next)) {
                    visited.insert(next);
                    waiting.push(next);
                }
            }
        }
        sort(group.begin(),group.end());
        result.push_back(group);
    }
    return result;
}
void SocialNetwork::loadSample() {
    friends.clear();
    while (!history.empty()) history.pop();
    for (const string name : {"Alice","Bob","Carol","David","Emma","Frank"}) addUser(name);
    for (const auto& edge : vector<pair<string,string>>{{"Alice","Bob"},{"Alice","Carol"},
            {"Bob","David"},{"Carol","David"},{"David","Emma"}})
        changeFriendship(edge.first,edge.second,true,false);
}
