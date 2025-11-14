#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <random>
#include <string>

#include "bloom_filter.hpp"

using namespace cs251;

// ---------- Simple Test Macros ----------
#define ASSERT_TRUE(x) if(!(x)) { std::cerr << "ASSERT_TRUE failed at line " << __LINE__ << "\n"; exit(1); }
#define ASSERT_FALSE(x) if(x) { std::cerr << "ASSERT_FALSE failed at line " << __LINE__ << "\n"; exit(1); }
#define ASSERT_THROW(stmt, ex_type) \
    try { stmt; std::cerr << "ASSERT_THROW failed at line " << __LINE__ << "\n"; exit(1); } \
    catch (ex_type&) {}
#define ASSERT_LE(a,b) if(!((a) <= (b))) { std::cerr << "ASSERT_LE failed at line " << __LINE__ << ": " << a << " > " << b << "\n"; exit(1); }

// ---------- Constructor validation ----------
void testConstructorValidation() {
    ASSERT_THROW(BloomFilter<std::string>(0, 3), std::invalid_argument);
    ASSERT_THROW(BloomFilter<std::string>(100, 0), std::invalid_argument);
    ASSERT_THROW(BloomFilter<std::string>(-5, -1), std::invalid_argument);
}

// ---------- Functional Tests ----------
void testInsertAndContainsStrings() {
    BloomFilter<std::string> filter(128, 4);
    filter.insert("apple");
    filter.insert("banana");
    filter.insert("cherry");
    ASSERT_TRUE(filter.lookup("apple"));
    ASSERT_TRUE(filter.lookup("banana"));
    ASSERT_TRUE(filter.lookup("cherry"));
    ASSERT_FALSE(filter.lookup("durian"));
}

void testDuplicateInsertsCountSize() {
    BloomFilter<int> filter(64, 2);
    filter.insert(42);
    filter.insert(42);
    ASSERT_TRUE(filter.lookup(42));
}

void testEqualObjectsBehavior() {
    struct Fake {
        int id;
        Fake(int i) : id(i) {}
        bool operator==(const Fake& other) const { return id == other.id; }
        std::string toString() const { return std::to_string(id); }
        std::size_t hash() const { return 12345; }
    };
    BloomFilter<Fake> filter(32, 3);
    Fake a1(1), a2(1), b(4);
    filter.insert(a1);
    ASSERT_TRUE(filter.lookup(a2));
    ASSERT_FALSE(filter.lookup(b));
}

void testClearResetsEverything() {
    BloomFilter<std::string> filter(64, 3);
    filter.insert("foo");
    filter.insert("bar");
    filter.clear();
    ASSERT_FALSE(filter.lookup("foo"));
    ASSERT_FALSE(filter.lookup("bar"));
}

// ---------- False Positive Rate Tests ----------
struct FPParams {
    int bitSize;
    int hashCount;
    int n;
    int trials;
    double maxFP;
};

void testFalsePositiveRate(const FPParams& p) {
    BloomFilter<int> filter(p.bitSize, p.hashCount);

    for (int i = 0; i < p.n; i++) {
        filter.insert(i);
    }

    int falsePos = 0;
    for (int j = p.n; j < p.n + p.trials; j++) {
        if (filter.lookup(j)) falsePos++;
    }

    double fpRate = static_cast<double>(falsePos) / p.trials;
    ASSERT_LE(fpRate, p.maxFP);
}

// ---------- Performance Tests ----------
void testContainsPerformance() {
    int n = 100000, queries = 1000000;
    BloomFilter<int> filter(8192, 4);

    for (int i = 0; i < n; i++) {
        filter.insert(i);
    }

    std::mt19937 rng(0);
    std::uniform_int_distribution<int> dist(0, n * 2 - 1);

    for (int i = 0; i < queries; i++) {
        filter.lookup(dist(rng));
    }
}

// ---------- Main ----------
int main() {
    std::cerr << "Constructor Validation:\n";
    testConstructorValidation();
    std::cerr << "Insert and Contains Validation:\n";
    testInsertAndContainsStrings();
    std::cerr << "Duplicate Inserts Validation:\n";
    testDuplicateInsertsCountSize();
    std::cerr << "Equals Object Validation:\n";
    testEqualObjectsBehavior();
    std::cerr << "Clear Validation:\n";
    testClearResetsEverything();

    FPParams fps[] = {
        {1024, 3, 100, 1000, 0.05},
        {2048, 5, 200, 2000, 0.03},
        {512, 4, 50, 500, 0.10}
    };
    for (const auto& p : fps) testFalsePositiveRate(p);

    testContainsPerformance();

    std::cout << "All tests passed!" << std::endl;
    return 0;
}