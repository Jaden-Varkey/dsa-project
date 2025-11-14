#pragma once

#include <cmath>

#include "better_hash_table.hpp"
#include "bloom_filter.hpp"

namespace cs251 {

class ProbabilisticFirewall {
    private:
    /**
     * Structure to hold results of the simulation for reuse.
     */
    struct SimulationResults {
        int falsePositives = 0;
        int totalNegativeQueries = 0;
    };

    /**
     * Helper to run the Bloom Filter setup and simulation.
     * It performs the optimal parameter calculation, filter initialization, 
     * insertion of words, and querying to determine FP count and Total Negatives.
     */
    SimulationResults runSimulation(int wordCount, double falsePositiveProbability, 
                                    const std::vector<std::string>& insertions, 
                                    const std::vector<std::string>& queries) {
        
        // 1. Calculate optimal parameters
        int m = optimalSize(wordCount, falsePositiveProbability);
        int k = optimalNumberOfHashFunctions(falsePositiveProbability);

        // 2. Setup Bloom Filter using optimal parameters
        BloomFilter<std::string> bf(m, k);

        // 3. Setup Hash Table for efficient O(1) average time 'inserted' word lookup.
        // We use the BetterHashTable to determine if a query was truly negative.
        BetterHashTable<std::string, bool> insertedWords(wordCount);
        
        // 4. Insert all words into both the hash table and the bloom filter
        for (const std::string& word : insertions) {
            bf.insert(word);
            insertedWords.insert(word, true); 
        }

        SimulationResults results;

        // 5. Query and count false positives/negative queries
        for (const std::string& query : queries) {
            // Check if the query word was in the original insertion set
            bool isInserted = insertedWords.containsKey(query);

            if (!isInserted) {
                // This is a TRUE NEGATIVE CANDIDATE (a word that should return false)
                results.totalNegativeQueries++;

                // Check the Bloom Filter
                bool bfLookupResult = bf.lookup(query);

                if (bfLookupResult) {
                    // It was NOT inserted, but the BF says it MIGHT be.
                    // This is a FALSE POSITIVE.
                    results.falsePositives++;
                }
            }
        }
        
        return results;
    }
public:
    /**
     * @implNote Make sure that the returned optimal size is rounded up to the closest multiple of 8
     * @param wordCount: number of words that will be inserted into the bloom filter
     * @param falsePositiveProbability: desired false positive probability
     * @return optimal size for the bloom filter using theoretical formula
     */
    int optimalSize(int wordCount, double falsePositiveProbability) {
        throw std::logic_error("ProbabilisticFirewall::" + std::string(__FUNCTION__) + " not implemented");
    }

    /**
     *
     * @param falsePositiveProbability: desired false positive probability
     * @return optimal number of hash functions to be used by bloom filter
     */
    int optimalNumberOfHashFunctions(double falsePositiveProbability) {
        throw std::logic_error("ProbabilisticFirewall::" + std::string(__FUNCTION__) + " not implemented");
    }

    /**
     *
     * @param wordCount: number of words that will be inserted into the bloom filter
     * @param falsePositiveProbability: desired false positive probability
     * @param insertions: array of words that will be inserted into the bloom filter
     * @param queries: array of query words that bloom filter need to respond to
     * @return number of false positive results (the Bloom Filter says that the word might be in the bloom filter when it's not)
     */
    int falsePositiveCount(int wordCount, double falsePositiveProbability, const std::vector<std::string>& insertions, const std::vector<std::string>& queries) {
        throw std::logic_error("ProbabilisticFirewall::" + std::string(__FUNCTION__) + " not implemented");
    }

    /**
     *
     * @param wordCount: number of words that will be inserted into the bloom filter
     * @param falsePositiveProbability: desired false positive probability
     * @param insertions: array of words that will be inserted into the bloom filter
     * @param queries: array of query words that bloom filter need to respond to
     * @return return the false positive rate
     */
    double getEmpiricalFalsePositiveProbability(int wordCount, double falsePositiveProbability, const std::vector<std::string>& insertions, const std::vector<std::string>& queries) {
        throw std::logic_error("ProbabilisticFirewall::" + std::string(__FUNCTION__) + " not implemented");
    }
};

} // namespace cs251