#include <iostream>
#include <vector>

#include "palindrome_protocol.hpp"

using namespace cs251;

int main() {
    int n;
    std::cin >> n; // number of nums

    std::vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        std::cin >> nums[i];
    }

    PalindromeProtocol proto;
    auto res = proto.findValidPalindromeSubsequence(nums);

    if (res.empty()) {
        std::cout << 0;
    } else {
        std::cout << 1 << "\n";
        for (size_t i = 0; i < res.size(); i++) {
            std::cout << res[i];
            if (i + 1 < res.size()) std::cout << " ";
        }
        std::cout << "\n";
    }

    return 0;
}
