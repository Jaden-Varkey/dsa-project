#pragma once

#include "better_hash_table.hpp"

namespace cs251 {

class PalindromeProtocol {
public:
    /**
     * Find a palindrome subsequence of length >= 5.
     * Try to leverage a hash table and vector to efficiently solve this problem.
     *
     * @param requestIds: all the request ids in order
     * @return a vector of indices that form an odd-length palindrome subsequence of length >= 5,
     *         or empty vector if none exists.
     */
    std::vector<int> findValidPalindromeSubsequence(const std::vector<int>& requestIds) {
        int n = requestIds.size();
        if (n < 5) {
            return {}; // Cannot form a palindrome of length 5
        }
        for (int i = 0; i < n - 4; ++i) {
            for (int m = i + 4; m < n; ++m) {
                if (requestIds[i] == requestIds[m]) {
                    int inner_range_size = m - 1 - (i + 1) + 1;
                    BetterHashTable<int, int> first_B_occurrence(inner_range_size);

                    for (int j_or_l = i + 1; j_or_l < m; ++j_or_l) {
                        int current_val = requestIds[j_or_l];
                        int* first_j_ptr = first_B_occurrence.get(current_val);

                        if (first_j_ptr == nullptr) {
                            first_B_occurrence.insert(current_val, j_or_l);
                        } else {
                            int real_j = *first_j_ptr;
                            int real_l = j_or_l;

                            if (real_l > (real_j + 1)) {
                                int real_k = real_j + 1;
                                return {i, real_j, real_k, real_l, m};
                            }
                        }
                    }
                }
            }
        }

        return {};
    }
};

} // namespace cs251