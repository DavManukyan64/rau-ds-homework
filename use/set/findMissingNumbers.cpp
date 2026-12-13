#include <iostream>
#include <vector>
#include <set>
#include <cassert>

std::vector<int> findMissingNumbers(const std::vector<int>& nums, int n) {
    std::set<int> present(nums.begin(), nums.end());
    std::vector<int> missing;
    for (int i = 1; i <= n; ++i) {
        if (present.find(i) == present.end()) {
            missing.push_back(i);
        }
    }
    return missing;
}

int main() {
    std::vector<int> nums = { 1, 3, 5, 6 };
    auto result = findMissingNumbers(nums, 6);
    assert(result == (std::vector<int>{2, 4}));

    for (int x : result) {
        std::cout << x << ' ';
    }
    std::cout << '\n';

    return 0;
}
