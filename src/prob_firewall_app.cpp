#include <vector>
#include <iostream>
#include <iomanip>

#include "prob_firewall.hpp"

using namespace cs251;

int main() {
    double p;
    int n, t;
    std::cin >> p >> n >> t;

    std::vector<std::string> insertions(n);
    for (int i = 0; i < n; i++) {
        std::cin >> insertions[i];
    }

    std::vector<std::string> queries(t);
    for (int i = 0; i < t; i++) {
        std::cin >> queries[i];
    }

    ProbabilisticFirewall fw;

    int m = fw.optimalSize(n, p);
    int k = fw.optimalNumberOfHashFunctions(p);

    int falsePositives = fw.falsePositiveCount(n, p, insertions, queries);
    double empiricalRate = fw.getEmpiricalFalsePositiveProbability(n, p, insertions, queries);

    std::cout << m << "\n";
    std::cout << k << "\n";
    std::cout << falsePositives << "\n";
    std::cout << std::fixed << std::setprecision(3) << empiricalRate << "\n";

    return 0;
}