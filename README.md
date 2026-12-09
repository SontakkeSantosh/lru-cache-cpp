# Thread-Safe LRU Cache (C++17)

A generic least-recently-used cache with O(1) `get` and `put`, built on
`std::unordered_map` + `std::list`, guarded by a mutex for multithreaded use.

## Build and run (Linux/macOS)

    make        # build demo and tests
    make test   # run unit tests
    make run    # run demo

## How it works
- The list holds entries from most to least recently used.
- The hash map points each key to its list node, so lookup is O(1).
- `splice` moves a node to the front in O(1) without copying.
- When full, the node at the back of the list is evicted.

## CI
GitHub Actions builds the project and runs the tests on every push and pull request.
