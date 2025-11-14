#pragma once

#include <cmath>

#include "better_hash_table.hpp"
#include "bloom_filter.hpp"

namespace cs251 {

class ProbabilisticFirewall {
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
        double m = (-n * ln_p) / ln_2_sq;
        
        // Use ceil to round up, then round to multiple of 8
        int ceiled_m = static_cast<int>(std::ceil(m));
        // Round up to nearest multiple of 8
        int final_m = ((ceiled_m + 7) / 8) * 8;
        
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
        double k = -std::log(p) / std::log(2.0);
        // Use ceil instead of round
        int int_k = static_cast<int>(std::ceil(k));
        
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
        int m = optimalSize(wordCount, falsePositiveProbability);
        int k = optimalNumberOfHashFunctions(falsePositiveProbability);
        
        if ((m <= 0) || (k <= 0)) {
            return 0;
        }
        
        BloomFilter<std::string> bf(m, k);
        BetterHashTable<std::string, bool> insertedWords;
        
        for (const std::string& word : insertions) {
            bf.insert(word);
            insertedWords.insert(word, true);
        }
        
        int falsePositives = 0;
        
        for (const std::string& query : queries) {
            bool actuallyInserted = insertedWords.containsKey(query);
            bool bloomFilterSaysYes = bf.lookup(query);
            
            if (!actuallyInserted && bloomFilterSaysYes) {
                falsePositives++;
            }
        }
        
        return falsePositives;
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
        int m = optimalSize(wordCount, falsePositiveProbability);
        int k = optimalNumberOfHashFunctions(falsePositiveProbability);
        
        if ((m <= 0) || (k <= 0)) {
            return 0.0;
        }
        
        BloomFilter<std::string> bf(m, k);
        BetterHashTable<std::string, bool> insertedWords;
        
        for (const std::string& word : insertions) {
            bf.insert(word);
            insertedWords.insert(word, true);
        }
        
        int falsePositives = 0;
        int trueNegatives = 0;
        
        for (const std::string& query : queries) {
            bool actuallyInserted = insertedWords.containsKey(query);
            bool bloomFilterSaysYes = bf.lookup(query);
            
            if (!actuallyInserted) {
                if (bloomFilterSaysYes) {
                    falsePositives++;
                } else {
                    trueNegatives++;
                }
            }
        }
        
        int totalNegativeQueries = falsePositives + trueNegatives;
        
        if (totalNegativeQueries == 0) {
            return 0.0;
        }
        
        return static_cast<double>(falsePositives) / totalNegativeQueries;
    }
};
} // namespace cs251

