#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

#include "../src/lru_cache.hpp"

static void test_basic_get_put() {
    LRUCache<int, std::string> c(2);
    c.put(1, "a");
    assert(c.get(1).value() == "a");
    assert(!c.get(99).has_value());
}

static void test_evicts_least_recently_used() {
    LRUCache<int, int> c(2);
    c.put(1, 10);
    c.put(2, 20);
    c.get(1);        // 2 becomes least recently used
    c.put(3, 30);    // evicts 2
    assert(c.get(1).has_value());
    assert(!c.get(2).has_value());
    assert(c.get(3).has_value());
}

static void test_update_existing_key() {
    LRUCache<int, int> c(2);
    c.put(1, 10);
    c.put(1, 11);
    assert(c.size() == 1);
    assert(c.get(1).value() == 11);
}

static void test_capacity_respected() {
    LRUCache<int, int> c(3);
    for (int i = 0; i < 10; ++i) c.put(i, i);
    assert(c.size() == 3);
}

static void test_zero_capacity_throws() {
    bool threw = false;
    try { LRUCache<int, int> c(0); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
}

 static void test_hit_miss_counters() {
    LRUCache<int, int> c(2);
    c.put(1, 10);
    c.get(1);   // hit
    c.get(2);   // miss
    assert(c.hits() == 1);
    assert(c.misses() == 1);
}

int main() {
    test_basic_get_put();
    test_evicts_least_recently_used();
    test_update_existing_key();
    test_capacity_respected();
    test_zero_capacity_throws();
    test_hits_miss_counters();
    std::cout << "All tests passed\n";
    return 0;
}
