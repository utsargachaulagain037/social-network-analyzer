# Social Network Connection Analyzer

CS1121 project for Utsarga Chaulagain (individual).

A small C++ console program that models users as vertices and friendships as undirected edges. It supports adding and searching users, adding/removing friendships, mutual friends, shortest connection paths, ranked friend suggestions, connected groups, and undoing friendship changes.

## Compile and run

Requires a C++11 compiler (Clang or GCC). No extra libraries.

```sh
mkdir -p build
c++ -std=c++11 -Wall -Wextra -pedantic main.cpp SocialNetwork.cpp -o build/social_network
./build/social_network
```

On Windows with MinGW, use the same compile command with `-o build/social_network.exe`, then run `build/social_network.exe`.

Choose **11**, then type **yes** to load the sample network. Choose **9** to view it. Names are case-sensitive; enter the spelling shown. Names may contain spaces; the console trims leading/trailing spaces. Loading the sample replaces all data and clears undo history after confirmation. Data is stored only during the current session.

## Quick demo

1. Load the sample with option 11 and `yes`.
2. Option 5, Alice and David: mutual friends are Bob and Carol.
3. Option 6, Alice and Emma: Alice -> Bob -> David -> Emma (3 edges).
4. Option 7, Alice: David is suggested with 2 mutual friends.
5. Option 10: one group of five people and isolated Frank.
6. Option 3, Emma and Frank; option 10 now shows one group.
7. Option 8 undoes that friendship. Option 10 shows two groups again.
8. Option 6, Alice and Frank: no connection found.

The complete actual console transcript is in `demo-output.txt`. Reproduce it with:

```sh
./build/social_network < demo-input.txt
```

## Data structures and algorithms

- `unordered_map<string, vector<string>>`: hash table mapping names to adjacency lists. Each friendship is stored in both directions.
- Queue and BFS: explore users in increasing distance from the source. A parent hash table records visited users and reconstructs a shortest path. BFS also finds connected components.
- Stack: stores successful friendship additions/removals. Undo reverses the most recent change without recording a new action. User creation is not undoable.
- Vectors: hold friends, paths, groups, and suggestions.
- Selection sort: explicitly implemented to rank suggestions by decreasing mutual-friend count, then name. `std::sort` alphabetizes ordinary displays.

The standard library supplies the containers; the project implements graph operations, BFS, mutual-friend logic, selection sort and undo logic. There is no custom hash-table implementation.

For V users, E friendships, maximum degree D and S suggestions: hash lookups average O(1); friendship checks/updates O(D); mutual friends O(D²) worst case; selection sorting O(S²). Text comparison costs are omitted. Basic BFS is O(V+E), but this implementation sorts copied neighbor lists for predictable output: traversal costs up to O(V+E+sum(deg(v) log deg(v))). Suggestions scan users and compute mutual friends, up to O(V D² + S²), plus alphabetical display sorting. Graph storage is O(V+E), with extra O(H) history for H successful friendship changes. This is designed for a small classroom network.

## Tests

```sh
c++ -std=c++11 -Wall -Wextra -pedantic -I. test_network.cpp SocialNetwork.cpp -o build/test_network
./build/test_network
```

Checks include duplicate/blank users, missing users, self-friendship, symmetric edges, duplicate edges, mutual friends, shortest paths, unreachable users, same-user paths, suggestion ranking/ties, connected groups, and repeated undo. Assertions must remain enabled (do not compile tests with `-DNDEBUG`).

## Files

- `main.cpp`: console menu.
- `SocialNetwork.h` and `SocialNetwork.cpp`: graph and algorithms.
- `test_network.cpp`: functional tests.
- `demo-input.txt` and `demo-output.txt`: reproducible demonstration.

## Project member and assistance

Utsarga Chaulagain (individual project). Codex assisted with generating the implementation, tests and documentation.

## Repository

https://github.com/utsargachaulagain037/social-network-analyzer
