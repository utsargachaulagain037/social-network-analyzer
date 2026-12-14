#include "SocialNetwork.h"
#include <cassert>
#include <iostream>
using namespace std;
int main() {
    SocialNetwork n;
    assert(n.groups().empty());
    assert(!n.undo());
    assert(!n.addUser("  "));
    assert(n.addUser("Alice"));
    assert(!n.addUser("Alice"));
    assert(!n.addFriend("Alice","Missing"));
    assert(!n.addFriend("Alice","Alice"));
    n.loadSample();
    assert(!n.undo());
    assert(n.users().size()==6);
    assert(n.areFriends("Alice","Bob") && n.areFriends("Bob","Alice"));
    assert(!n.addFriend("Bob","Alice"));
    assert((n.mutual("Alice","David")==vector<string>{"Bob","Carol"}));
    assert((n.shortestPath("Alice","Emma")==vector<string>{"Alice","Bob","David","Emma"}));
    assert(n.shortestPath("Alice","Frank").empty());
    assert(n.shortestPath("Alice","Missing").empty());
    assert((n.shortestPath("Alice","Alice")==vector<string>{"Alice"}));
    auto suggestions = n.suggestions("Alice");
    assert(suggestions.size()==1 && suggestions[0].first=="David" && suggestions[0].second==2);
    assert(n.suggestions("Missing").empty());
    auto groups=n.groups();
    assert(groups.size()==2 && groups[0].size()==5 && groups[1]==vector<string>{"Frank"});
    assert(n.removeFriend("Alice","Bob"));
    assert(!n.areFriends("Alice","Bob") && !n.areFriends("Bob","Alice"));
    assert(!n.removeFriend("Alice","Bob"));
    assert(n.undo() && n.areFriends("Alice","Bob"));
    assert(!n.undo());
    assert(n.addFriend("Emma","Frank"));
    assert(n.groups().size()==1);
    assert(n.undo() && n.groups().size()==2);
    // Rank by mutual count, then break equal scores alphabetically.
    SocialNetwork rank;
    for (const string name : {"Me","A","B","C","D","E"}) rank.addUser(name);
    for (const string name : {"A","B"}) rank.addFriend("Me",name);
    rank.addFriend("A","C"); rank.addFriend("A","D");
    rank.addFriend("A","E"); rank.addFriend("B","E");
    assert((rank.suggestions("Me")==vector<pair<string,int>>{{"E",2},{"C",1},{"D",1}}));
    assert(rank.undo() && !rank.areFriends("B","E"));
    assert(rank.undo() && !rank.areFriends("A","E"));
    cout << "PASS: graph updates, validation, mutual friends, BFS paths, groups,\n"
         << "suggestion ranking, tie ordering, and stack undo.\n";
}
