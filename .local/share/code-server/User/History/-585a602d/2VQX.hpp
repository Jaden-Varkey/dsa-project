#pragma once

#include <cmath>

#include "better_hash_table.hpp"
#include "bloom_filter.hpp"

namespace cs251 {

class ProbabilisticFirewall {
    private:
    /**
     * Structure to hold simulation results for reuse
     */
    struct SimulationResults {
        int falsePositives = 0;
        int totalNegativeQueries = 0;
    };

    /**
     * Helper to run the Bloom Filter setup and simulation.
     * It performs the optimal parameter calculation, filter initialization, 
     * insertion of words, and querying to determine false positives true negatives.
     */
    SimulationResults runSimulation(int wordCount, double falsePositiveProbability, 
                                    const std::vector<std::string>& insertions, 
                                    const std::vector<std::string>& queries) {
        
        int m = optimalSize(wordCount, falsePositiveProbability);
        int k = optimalNumberOfHashFunctions(falsePositiveProbability);

        // Edge Cases
        if ((m <= 0) || (k <= 0)) {
            return {0, 0};
        }

        BloomFilter<std::string> bf(m, k);

        BetterHashTable<std::string, bool> insertedWords(wordCount);
        
        for (const std::string& word : insertions) {
            bf.insert(word);
            insertedWords.insert(word, true); 
        }

        SimulationResults results;

        for (const std::string& query : queries) {
            bool isInserted = insertedWords.containsKey(query);
            if (!isInserted) {
                results.totalNegativeQueries++;
                bool bfLookupResult = bf.lookup(query);
                if (bfLookupResult) {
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
        if ((wordCount <= 0) || (falsePositiveProbability <= 0.0) || (falsePositiveProbability >= 1.0)) {
            return 0; 
        }
        
        double n = static_cast<double>(wordCount);
        double p = falsePositiveProbability;

        double ln_p = std::log(p);
        double ln_2 = std::log(2.0);
        double ln_2_sq = ln_2 * ln_2;

        double float_m = std::ceil( (-n * ln_p) / ln_2_sq );
        
        int int_m = static_cast<int>(float_m);
        int final_m = ((int_m + 7) / 8) * 8;
        
        return final_m;
    }

    /**
     *
     * @param falsePositiveProbability: desired false positive probability
     * @return optimal number of hash functions to be used by bloom filter
     */
    int optimalNumberOfHashFunctions(double falsePositiveProbability) {
        if ((falsePositiveProbability <= 0.0) || (falsePositiveProbability >= 1.0)) {
            return 1; 
        }
   
        double p = falsePositiveProbability;
        double float_k = std::round( -std::log(p) / std::log(2.0) );
        int int_k = static_cast<int>(float_k);
        
        return std::max(1, int_k);
    }

    /**
     *
     * @param wordCount: number of words that will be inserted into the bloom filter
     * @param falsePositiveProbability: desired false positive probability
     * @param insertions: array of words that will be inserted into the bloom filter
     * @param queries: array of query words that bloom filter need to respond to
     * @return number of false positive results (the Bloom Filter says that the word might be in the bloom filter when it's not)
     */
    int falsePositiveCount(int wordCount, double falsePositiveProbability, 
                           const std::vector<std::string>& insertions, 
                           const std::vector<std::string>& queries) {
        SimulationResults results = runSimulation(wordCount, falsePositiveProbability, insertions, queries);
        return results.falsePositives;
    }

    /**
     *
     * @param wordCount: number of words that will be inserted into the bloom filter
     * @param falsePositiveProbability: desired false positive probability
     * @param insertions: array of words that will be inserted into the bloom filter
     * @param queries: array of query words that bloom filter need to respond to
     * @return return the false positive rate
     */
    double getEmpiricalFalsePositiveProbability(int wordCount, double falsePositiveProbability, 
                                                const std::vector<std::string>& insertions, 
                                                const std::vector<std::string>& queries) {       
        SimulationResults results = runSimulation(wordCount, falsePositiveProbability, insertions, queries);
        if (results.totalNegativeQueries == 0) {
            return 0.0; 
        }
        return static_cast<double>(results.falsePositives) / results.totalNegativeQueries;
    }
};
} // namespace cs251