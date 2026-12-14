#include "SocialNetwork.h"
#include <iostream>
using namespace std;

bool readName(const string& prompt, string& name) {
    cout << prompt;
    if (!getline(cin,name)) return false;
    size_t first = name.find_first_not_of(" \t\r");
    if (first == string::npos) name.clear();
    else name = name.substr(first,name.find_last_not_of(" \t\r")-first+1);
    return true;
}
void printList(const vector<string>& list, const string& separator=", ") {
    if (list.empty()) cout << "(none)";
    for (size_t i=0; i<list.size(); ++i) {
        if (i) cout << separator;
        cout << list[i];
    }
    cout << '\n';
}
int main() {
    SocialNetwork network;
    string choice,a,b;
    cout << "Social Network Connection Analyzer\nNames are case-sensitive. Data stays in memory during this session.\n";
    while (true) {
        cout << "\n1. Add user\n2. Search user / show friends\n3. Add friendship\n"
             << "4. Remove friendship\n5. Mutual friends\n6. Shortest connection\n"
             << "7. Friend suggestions\n8. Undo last friendship change\n9. Show network\n"
             << "10. Show connected groups\n11. Load sample (replaces current network)\n0. Exit\nChoice: ";
        if (!getline(cin,choice) || choice=="0") break;
        if (choice=="1") {
            if (!readName("New name: ",a)) break;
            cout << (network.addUser(a) ? "User added.\n" : "Cannot add: blank or duplicate name.\n");
        } else if (choice=="2" || choice=="7") {
            if (!readName("Name: ",a)) break;
            if (!network.hasUser(a)) { cout << "User not found.\n"; continue; }
            if (choice=="2") { cout << "Friends of " << a << ": "; printList(network.getFriends(a)); }
            else {
                auto result = network.suggestions(a);
                if (result.empty()) cout << "No suggestions.\n";
                for (const auto& entry : result) cout << entry.first << ": " << entry.second << " mutual friend(s)\n";
            }
        } else if (choice=="3" || choice=="4" || choice=="5" || choice=="6") {
            if (!readName("First user: ",a) || !readName("Second user: ",b)) break;
            if (!network.hasUser(a) || !network.hasUser(b)) { cout << "User not found.\n"; continue; }
            if (choice=="3") cout << (network.addFriend(a,b) ? "Friendship added.\n" : "Cannot add: same user or already friends.\n");
            if (choice=="4") cout << (network.removeFriend(a,b) ? "Friendship removed.\n" : "Cannot remove: no such friendship.\n");
            if (choice=="5") { cout << "Mutual friends: "; printList(network.mutual(a,b)); }
            if (choice=="6") {
                auto path = network.shortestPath(a,b);
                if (path.empty()) cout << "No connection found.\n";
                else { cout << "Shortest path (" << path.size()-1 << " friendship(s)): "; printList(path," -> "); }
            }
        } else if (choice=="8") cout << (network.undo() ? "Last friendship change undone.\n" : "Nothing to undo.\n");
        else if (choice=="9") {
            if (network.users().empty()) cout << "Network is empty.\n";
            for (const string& user : network.users()) { cout << user << ": "; printList(network.getFriends(user)); }
        } else if (choice=="10") {
            auto groups = network.groups();
            cout << groups.size() << " connected group(s)\n";
            for (size_t i=0; i<groups.size(); ++i) { cout << "Group " << i+1 << ": "; printList(groups[i]); }
        } else if (choice=="11") {
            string confirm;
            if (!readName("Replace all data and undo history? Type yes: ",confirm)) break;
            if (confirm=="yes") { network.loadSample(); cout << "Sample loaded.\n"; }
            else cout << "Cancelled.\n";
        } else cout << "Invalid choice. Enter a menu number.\n";
    }
    cout << "Goodbye.\n";
}
