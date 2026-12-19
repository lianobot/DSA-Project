# CS-250 Semester Project: Social Network (Domain A)

A console program that loads students and friendships from two CSV files, then:

1. stores the students in a **linked list** (Component 1)
2. indexes them in a **hash table** for fast lookup by ID (Component 2)
3. connects them in a **graph** and finds who is reachable with **BFS/DFS** (Component 3)
4. ranks students by number of friends with a **merge sort** (Component 4, track B)

## Build and run

```
g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined -Isrc \
    src/*.cpp -o social_app
./social_app                              # uses data/records.csv and data/edges.csv
./social_app data/records.csv data/edges.csv 118   # optional: choose the BFS start ID
```

Run all checks (banned-STL scan, strict build, every test under the sanitizers): `bash tools/check_rules.sh`. Or use CMake: ( `cmake -S . -B build && cmake --build build && ctest --test-dir build`.)

## Folder layout

| Folder | Contents |
|---|---|
| `src/` | The four components, the loader, and `main.cpp` |
| `tests/` | One test file per component, plus the integration test and the timing benchmark |
| `data/` | Real dataset (`records.csv`, `edges.csv`), hand-checked answers (`expected_*.txt`), and small files used by the tests |
| `docs/` | Report notes |

## Team and roles

| Member | Role | Files |
|---|---|---|
| (Muhammad Abdullah Rishi, 551832) | Storage + Test and integration | `LinkedList`, `Loader`, `test_integration` |
| (Mubeen Fatima, Reg. No) | Validation and lookup | `HashTable`, `bench_timing` |
| (Afeera Usman, 551938) | Smart feature | `Ranking` |
| (Basma Hussain, 576677) | Graph and data | `Graph`, `data/` |

## Coding conventions

* Classes `PascalCase`, functions and variables `camelCase`, private members end with `_`, constants `UPPER_CASE`.
* 4 spaces, braces on the same line, one class per `.h`/`.cpp` pair.
* Raw pointers and manual memory: every `new` has a matching `delete`. Only `LinkedList` owns `Student` objects; the hash table and graph hold `Student*` pointers into it.
* No STL containers in Components 1-4. `std::string` and iostream are allowed.
* Commit under your own name with small messages, e.g. `HashTable: implement find()`.

## Input format

* `records.csv`: `id,name,batch,club`
* `edges.csv`: `source_id,target_id`

On load, a duplicate ID, an edge to an unknown ID, a self-loop, a duplicate edge, or a malformed row is rejected and reported as `[REJECTED] <file> line N: reason`.