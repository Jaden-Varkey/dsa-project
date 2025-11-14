#pragma once

#include <vector>
#include <iostream>

namespace cs251 {

template <typename K, typename = void>
struct has_hash_method : std::false_type {};

template <typename K>
struct has_hash_method<K, std::void_t<decltype(std::declval<K>().hash())>> : std::true_type {};

template <typename K, typename = void>
struct has_to_string_method : std::false_type {};

template <typename K>
struct has_to_string_method<K, std::void_t<decltype(std::declval<K>().toString())>> : std::true_type {};

template <typename K>
class BloomFilter {
private:
    /** Default bit-array size. */
    static constexpr int INIT_BIT_SIZE   = 1024;

    /** Default number of hash functions. */
    static constexpr int INIT_HASH_COUNT = 3;

    /** Number of bits that the bloom filter can use */
    int bitSize;

    /** Number of hash functions that the bloom filter will use */
    int hashCount;

    /** Byte array to allow for bitwise manipulation */
    std::vector<uint8_t> bits;

    /** Hash Function */
    int hash(const K& key, int seed, int m) const {

        int firstHash;
        if constexpr (has_hash_method<K>::value) {
            firstHash = static_cast<int>(key.hash() % m);
        } else {
            firstHash = static_cast<int>(std::hash<K>{}(key) % m);
        }
        int secondHash = 1;
        int primeBase = 131; // base for polynomial rolling hash

        std::string str;
        if constexpr (has_hash_method<K>::value) {
            str = key.toString();  // custom type with toString()
        } else if constexpr (std::is_same<K, std::string>()) {
            str = key;             // already a string
        } else {
            str = std::to_string(key); // numeric types
        }

        for (char c : str) {
            secondHash = (primeBase * secondHash + static_cast<int>(c)) % m;
        }

        return ((firstHash + (seed * secondHash) % m + (seed * seed) % m) % m + m) % m;
    }

public:
    // Default constructor
    BloomFilter() : BloomFilter(INIT_BIT_SIZE, INIT_HASH_COUNT) {}

    /**
     *
     * @param bitSize: number of bits in the filter
     * @param hashCount: number of different hash functions to use
     * @throws Invalid Argument Exception if either parameter is <= 0
     */
    BloomFilter(int bitSize, int hashCount) {
        throw std::logic_error("BloomFilter::" + std::string(__FUNCTION__) + " not implemented");
    }

    /**
     * Add a value to the bloom filter
     * @param key: value to be added
     */
    void insert(const K& key) {
        throw std::logic_error("BloomFilter::" + std::string(__FUNCTION__) + " not implemented");
    }

    /**
     * Check whether the given key might be in the filter
     * @param key: value to check
     * @return true if the given key might be in the filter, false if it's definitely not.
     */
    bool lookup(const K& key) const {
        throw std::logic_error("BloomFilter::" + std::string(__FUNCTION__) + " not implemented");
    }

    /**
     * Empties the bloom filter
     */
    void clear() {
        throw std::logic_error("BloomFilter::" + std::string(__FUNCTION__) + " not implemented");
    }
};

} // namespace cs251
