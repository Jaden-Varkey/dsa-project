#include <iostream>
#include <chrono>
#include <random>

#include "better_hash_table.hpp"

// --- Assertion Macros (JUnit-style) ---
#define ASSERT_TRUE(x) if(!(x)) { std::cerr << "ASSERT_TRUE failed at line " << __LINE__ << "\n"; exit(1); }
#define ASSERT_FALSE(x) if(x) { std::cerr << "ASSERT_FALSE failed at line " << __LINE__ << "\n"; exit(1); }
#define ASSERT_EQ(a,b) if(!((a)==(b))) { std::cerr << "ASSERT_EQ failed at line " << __LINE__ << ": " << (a) << " != " << (b) << "\n"; exit(1); }
#define ASSERT_NULL(x) if(x) { std::cerr << "ASSERT_NULL failed at line " << __LINE__ << "\n"; exit(1); }
#define FAIL(msg) { std::cerr << "FAIL at line " << __LINE__ << ": " << msg << "\n"; exit(1); }

// --- Test Cases ---

void sanityCheck() {
    cs251::BetterHashTable<int,int> table(4);
    table.insert(1,2); table.insert(2,3); table.insert(3,4); table.insert(4,5);

    ASSERT_TRUE(table.containsKey(1));
    ASSERT_TRUE(table.containsKey(2));
    ASSERT_TRUE(table.containsKey(3));
    ASSERT_TRUE(table.containsKey(4));

    ASSERT_EQ(*table.get(1), 2);
    ASSERT_EQ(*table.get(2), 3);
    ASSERT_EQ(*table.get(3), 4);
    ASSERT_EQ(*table.get(4), 5);

    ASSERT_EQ(table.size(), 4);

    table.clear();
    ASSERT_EQ(table.size(), 0);
}

void testNullAndNotFound() {
    cs251::BetterHashTable<int,int> table(3);

    ASSERT_FALSE(table.containsKey(1));
    ASSERT_NULL(table.get(1));

    table.insert(1,2);
    ASSERT_TRUE(table.containsKey(1));
    ASSERT_EQ(*table.get(1), 2);

    ASSERT_FALSE(table.containsKey(2));
    ASSERT_NULL(table.get(2));
}

void testGetContains() {
    cs251::BetterHashTable<int,int> table(3);
    table.insert(1,2);
    table.insert(2,3);
    table.insert(3,4);

    ASSERT_TRUE(table.containsKey(1));
    ASSERT_TRUE(table.containsKey(2));
    ASSERT_TRUE(table.containsKey(3));

    ASSERT_EQ(*table.get(1), 2);
    ASSERT_EQ(*table.get(2), 3);
    ASSERT_EQ(*table.get(3), 4);
}

void testExtensiveUsage() {
    cs251::BetterHashTable<int,int> table(100);
    for (int i=0; i<100; i++) table.insert(i,i*10);

    for (int i=0; i<100; i++) {
        ASSERT_TRUE(table.containsKey(i));
        ASSERT_EQ(*table.get(i), i*10);
    }

    ASSERT_FALSE(table.containsKey(101));
    ASSERT_NULL(table.get(101));

    table.remove(50);
    ASSERT_FALSE(table.containsKey(50));
    ASSERT_NULL(table.get(50));
    ASSERT_EQ(table.size(), 99);
}

void testClustering() {
    cs251::BetterHashTable<int,int> table(5);
    for (int i=0; i<20; i++) table.insert(i,i);

    for (int i=0; i<20; i++) {
        ASSERT_TRUE(table.containsKey(i));
        ASSERT_EQ(*table.get(i), i);
    }
}

void testEquivalence() {
    cs251::BetterHashTable<int,int> table1(10);
    cs251::BetterHashTable<int,int> table2(10);

    for (int i=0; i<10; i++) {
        table1.insert(i,i+1);
        table2.insert(i,i+1);
    }

    for (int i=0; i<10; i++) {
        ASSERT_EQ(*table1.get(i), *table2.get(i));
    }
}

void testEfficientHashTable() {
    using namespace std::chrono;
    const int MAX_CONTAINS_TIME_MS = 3000;
    const int MAX_NUMS = 1000000;
    const int MAX_QUERIES = 10*MAX_NUMS;

    cs251::BetterHashTable<int,int> table(MAX_NUMS);
    for (int i=0; i<MAX_NUMS; i++) table.insert(i,i);

    std::mt19937 rng(0);
    std::uniform_int_distribution<int> dist(0, MAX_NUMS-1);

    auto start = high_resolution_clock::now();
    for (int i=0; i<MAX_QUERIES; i++) {
        ASSERT_TRUE(table.containsKey(dist(rng)));
    }
    auto finish = high_resolution_clock::now();

    auto duration = duration_cast<milliseconds>(finish-start).count();
    if (duration > MAX_CONTAINS_TIME_MS) {
        FAIL("Ran too long, likely failing from bad caching or bad implementation");
    }
}

void testSameKeyUpdated() {
    cs251::BetterHashTable<int,int> table(3);
    table.insert(1,10);
    ASSERT_EQ(*table.get(1), 10);

    table.insert(1,20);
    ASSERT_EQ(*table.get(1), 20);

    table.insert(1,30);
    ASSERT_EQ(*table.get(1), 30);

    ASSERT_EQ(table.size(), 1);
}

// --- Main Runner ---
int main() {
    std::cerr << "Sanity Check:\n";
    sanityCheck();
    std::cerr << "Null and Not Found:\n";
    testNullAndNotFound();
    std::cerr << "Get Contains:\n";
    testGetContains();
    std::cerr << "Extensive Usage:\n";
    testExtensiveUsage();
    std::cerr << "Clustering:\n";
    testClustering();
    std::cerr << "Equivalence:\n";
    testEquivalence();
    std::cerr << "Efficiency:\n";
    testEfficientHashTable();
    std::cerr << "Same Key Update:\n";
    testSameKeyUpdated();

    std::cout << "All tests passed!\n";
    return 0;
}