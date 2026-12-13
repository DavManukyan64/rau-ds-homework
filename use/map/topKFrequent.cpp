#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <cassert>

std::vector<int> topKFrequent(const std::vector<int>& nums, int k) {
    std::map<int, int> freq;

    for (size_t i = 0; i < nums.size(); i++) {
        freq[nums[i]]++;
    }

    std::vector<std::pair<int, int>> items;
    for (const auto& pair : freq) {
        items.push_back({ pair.second, pair.first });
    }

    std::sort(items.begin(), items.end(), [](const auto& a, const auto& b) {
        if (a.first != b.first) {
            return a.first > b.first;
        }
        return a.second < b.second;
        });

    std::vector<int> result;
    for (int i = 0; i < k && static_cast<size_t>(i) < items.size(); i++) {
        result.push_back(items[i].second);
    }

    return result;
}

void test_topKFrequent() {
    assert(topKFrequent({ 1, 1, 1, 2, 2, 3 }, 2) == (std::vector<int>{ 1, 2 }));
    assert(topKFrequent({ 1 }, 1) == (std::vector<int>{ 1 }));
    assert(topKFrequent({ 4, 4, 4, 1, 1, 2, 2, 2, 3 }, 2) == (std::vector<int>{ 2, 4 }));

    std::cout << "All tests passed" << std::endl;
}

int main() {
    test_topKFrequent();

    std::vector<int> nums = { 1, 1, 1, 2, 2, 3 };
    auto result = topKFrequent(nums, 2);

    for (size_t i = 0; i < result.size(); i++) {
        std::cout << result[i] << ' ';
    }
    std::cout << '\n';

    return 0;
}
