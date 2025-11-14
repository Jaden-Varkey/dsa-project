#include <vector>
#include <memory>
#include <climits>

namespace cs251 {

/**
 * @param <K> Type of key the hash table is holding
 * @param <V> Type of value the hash table is holding
 */
template <typename K, typename V>
class BetterHashTable {
private:
    /**
     * Initial size of hash table.
     */
    static constexpr int INIT_CAPACITY = (1 << 4) + 3; // 19
    /**
     * Determines the maximum ratio of number of elements to array size.
     * If the number of elements stored is > LOAD_FACTOR, it should increase
     *   the capacity of the array according to INCREASE_FACTOR.
     * Our hash table will not decrease its size for the duration of its lifetime.
     */
    static constexpr double LOAD_FACTOR = 0.45;

    /**
     * Determines how much to increase the array's capacity.
     * If the array needs to increase in size (see load factor), it should prefer to
     *   increase by the old capacity * INCREASE_FACTOR.  If it cannot increase by
     *   that much (max int), it should increase by some small quantity (<100).
     */
    static constexpr int INCREASE_FACTOR = 2;
    static constexpr int CAPACITY_INCREMENT = 1 << 5;  // 32

    /**
     * Simple storage unit for our hash table
     *
     * 251 students: When you remove an entry in the table, you cannot simply set it to null.
     *    Because we are using quadratic probing, there could be a "chain" of probing misses
     *    which would be disrupted if we just set the current node to null.  Having a "deleted"
     *    field allows us to continue successfully searching for any object whose hash
     *    matches the object we are deleting.  It is up to you to figure out the best way to
     *    use this field, no further guidance will be given.
     */
    struct Node {
        K key;
        V value;
        bool deleted;
        Node(const K& k, const V& v, bool d = false) : key(k), value(v), deleted(d) {}
    };

    /**
     * Array to store elements  (according to the implementation
     *   note in the class header comment).
     */
    std::vector<Node*> table;
    int numElements;
    int currentCapacity;

    /**
     * Returns a positive hash of the given key
     * @param key key to hash
     * @return positive hashed value
     */
    int usefulHash(const K& key) const {
        return std::hash<K>{}(key) & 0x7FFFFFFF;
    }


    /**
     * Helper function to check if a number is prime.
     * @param n Number to check.
     * @return true if n is prime, false otherwise.
     */
    bool isPrime(int n) const {
        if (n <= 1) {
            return false;
        }
        if (n <= 3) {
            return true;
        }
        if (((n % 2) == 0) || ((n % 3) == 0)) {
            return false;
        }
        for (int i = 5; i * i <= n; i = i + 6) {
            if (((n % i) == 0) || ((n % (i + 2)) == 0)) {
                return false;
            }
        }
        return true;
    }


    /**
     * Helper function to find the next prime number >= n.
     * @param n Starting number.
     * @return The next prime number.
     */
    int findNextPrime(int n) const {
        if (n <= 1) {
            return 2;
        }
        int prime = n;
        if ((prime % 2) == 0) {
            prime++;
        }
        while (!isPrime(prime)) {
            prime = prime + 2;
        }
        return prime;
    }


    /**
     * Resizes and rehashes the table when the load factor is exceeded.
     */
    void rehash() {
        std::vector<Node*> oldTable = table;
        int oldCapacity = currentCapacity;

        long long newCapacity = (long long)oldCapacity * INCREASE_FACTOR;
        if (newCapacity > INT_MAX) {
            newCapacity = (long long)oldCapacity + CAPACITY_INCREMENT;
            if (newCapacity > INT_MAX) {
                newCapacity = INT_MAX;
            }
        }

        currentCapacity = findNextPrime((int)newCapacity);
        
        table.assign(currentCapacity, nullptr);
        numElements = 0;

        for (int i = 0; i < oldCapacity; ++i) {
            if ((oldTable[i] != nullptr) && (!oldTable[i]->deleted)) {
                insert(oldTable[i]->key, oldTable[i]->value);
            }
            if (oldTable[i] != nullptr) {
                delete oldTable[i];
            }
        }
    }

public:
    BetterHashTable() : numElements(0), currentCapacity(INIT_CAPACITY) {
        table.assign(INIT_CAPACITY, nullptr);
    }

    /**
     * Constructor that initializes the hash table with an initial capacity
     * @param initialCapacity initial table capacity
     * @throws Invalid Argument Exception if the initial capacity is negative
     */
    explicit BetterHashTable(int initialCapacity) : numElements(0) {
        if (initialCapacity < 0) {
            throw std::invalid_argument("BetterHashTable::" + std::string(__FUNCTION__) + " initial capacity cannot be negative");
        }
        if (initialCapacity == 0) {
            currentCapacity = INIT_CAPACITY;
        } else {
            currentCapacity = findNextPrime(initialCapacity);
        }
        table.assign(currentCapacity, nullptr);
    }

    /**
     * Destructor to clean up allocated memory.
     */
    virtual ~BetterHashTable() {
        clear(); // Clear will delete all nodes
    }

    /**
     * Places the item in the hash table.
     * Passing a key already in the table will modify the original entry in the table.
     *
     * @param key   key to associate with the value
     * @param value item to store in the hash table
     */
    void insert(const K& key, const V& value) {
        if ((double)(numElements + 1) / currentCapacity > LOAD_FACTOR) {
            rehash();
        }

        int h = usefulHash(key) % currentCapacity;
        int currentPosition;
        int firstDeleted = -1;

        for (int i = 0; i < currentCapacity; ++i) {
            currentPosition = (h + (long long)i * i) % currentCapacity;
            
            if (table[currentPosition] == nullptr) {
                int insertPosition = (firstDeleted != -1) ? firstDeleted : currentPosition;

                if (firstDeleted != -1) {
                    delete table[firstDeleted];
                }

                table[insertPosition] = new Node(key, value);
                numElements++;
                return;
            }

            if ((table[currentPosition]->key == key) && !table[currentPosition]->deleted) {
                table[currentPosition]->value = value;
                return;
            }

            if (table[currentPosition]->deleted && (firstDeleted == -1)) {
                firstDeleted = currentPosition;
            }
        }

        if (firstDeleted != -1) {
            delete table[firstDeleted];
            table[firstDeleted] = new Node(key, value);
            numElements++;
            return;
        }
    }

    /**
     * Removes the key, value pair associated with the given key
     *
     * @param key key/value to remove
     */
    void remove(const K& key) {
        int h = usefulHash(key) % currentCapacity;
        int currentPosition;

        for (int i = 0; i < currentCapacity; ++i) {
            currentPosition = (h + (long long)i * i) % currentCapacity;

            if (table[currentPosition] == nullptr) {
                return;
            }

            if ((table[currentPosition]->key == key) && !table[currentPosition]->deleted) {
                table[currentPosition]->deleted = true;
                numElements--;
                return;
            }
        }
    }

    /**
     * Retrieves a value based on the given key
     *
     * @param key key to search by
     * @return pointer to the value associated with the key or null if it does not exist
     */
    V* get(const K& key) const {
        int h = usefulHash(key) % currentCapacity;
        int currentPosition;

        for (int i = 0; i < currentCapacity; ++i) {
            currentPosition = (h + (long long)i * i) % currentCapacity;

            if (table[currentPosition] == nullptr) {
                return nullptr;
            }

            if (table[currentPosition]->key == key && !table[currentPosition]->deleted) {
                return &(table[currentPosition]->value);
            }
        }
        return nullptr;
    }

    /**
     * Returns true if this hash table contains the given key.
     *
     * @param key key to check for
     * @return true iff the hash table contains a mapping for the specified key,
     */
    bool containsKey(const K& key) const {
        return get(key) != nullptr;
    }

    /**
     * Empties the hash table.
     */
    void clear() {
        for (int i = 0; i < currentCapacity; ++i) {
            if (table[i] != nullptr) {
                delete table[i];
                table[i] = nullptr;
            }
        }
        numElements = 0;
        currentCapacity = INIT_CAPACITY;
        table.assign(INIT_CAPACITY, nullptr);
    }

    /**
     * Returns the number of items in the hash table
     *
     * @return integer representing the number of elements in the hash table
     */
    int size() const {
        throw std::logic_error("BetterHashTable::" + std::string(__FUNCTION__) + " not implemented");
    }
};

} // namespace cs251
