# SocialNet Simulator

A command-line simulator for the backend of a social network, written in C++11 for COL106 (Data Structures), Long Assignment 2. The friendship graph and the AVL tree that stores posts are implemented from scratch.

## Build and run

```sh
./compile.sh
./socialnet
```

Type commands one per line and end with Ctrl+D (Ctrl+Z then Enter on Windows). To run commands from a file:

```sh
./socialnet < tests/sample_input.txt
```

To check the sample output:

```sh
./socialnet < tests/sample_input.txt | diff - tests/expected_output.txt
```

## Commands

| Command | Effect |
| --- | --- |
| `ADD USER <username>` | Adds a user with no friends or posts |
| `ADD FRIEND <username1> <username2>` | Makes two existing users friends |
| `LIST FRIENDS <username>` | Prints the user's friends alphabetically |
| `SUGGEST FRIENDS <username> <N>` | Prints up to N friends of friends, most mutual friends first, ties alphabetical |
| `DEGREES OF SEPARATION <username1> <username2>` | Prints the shortest friendship path length, or -1 if there is none |
| `ADD POST <username> "<post content>"` | Adds a post |
| `OUTPUT POSTS <username> <N>` | Prints the latest N posts, newest first; -1 prints all |

Command keywords are uppercase. Usernames cannot contain spaces. Usernames and post contents are case-insensitive, so both are stored and printed in lowercase. Errors, such as an unknown user, go to stderr.

## Design

| File | Contents |
| --- | --- |
| `avl_tree.hpp`, `avl_tree.cpp` | AVL tree of posts, keyed by creation time |
| `social_network.hpp`, `social_network.cpp` | User graph as adjacency lists |
| `main.cpp` | Command parsing and output |

A hash map takes each username to its vertex. Posts get their timestamps from a global counter, so no two are equal.

| Operation | Time |
| --- | --- |
| Add user | O(1) average |
| Add friend | O(F) |
| List friends | O(F log F) |
| Suggest friends | O(S + C log C) |
| Degrees of separation | O(V + E) |
| Add post | O(log P) |
| Output N posts | O(log P + N) |

F is the user's friend count, S the sum of the friend counts of their friends, C the number of candidates, and P the user's post count.
