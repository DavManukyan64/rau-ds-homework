#include <iostream>
#include <vector>
#include <set>
#include <cassert>

std::vector<int> symmetricDifference(const std::vector<int>& arr1, const std::vector<int>& arr2) {
    std::set<int> s1(arr1.begin(), arr1.end());
    std::set<int> s2(arr2.begin(), arr2.end());
    std::vector<int> result;

    for (int x : s1) {
        if (s2.find(x) == s2.end()) {
            result.push_back(x);
        }
    }

    for (int x : s2) {
        if (s1.find(x) == s1.end()) {
            result.push_back(x);
        }
    }

    return result;
}

void test_symmetricDifference() {
    std::vector<int> arr1 = { 1, 2, 3, 4 };
    std::vector<int> arr2 = { 3, 4, 5, 6 };

    assert(symmetricDifference(arr1, arr2) == (std::vector<int>{ 1, 2, 5, 6 }));
    assert(symmetricDifference({ 1, 2, 3 }, { 1, 2, 3 }).empty());
    assert(symmetricDifference({}, { 1, 2, 3 }) == (std::vector<int>{ 1, 2, 3 }));
    assert(symmetricDifference({ 4, 2 }, {}) == (std::vector<int>{ 2, 4 }));
    assert(symmetricDifference({}, {}).empty());
    assert(symmetricDifference({ 1, 1, 2, 2 }, { 2, 3, 3 }) == (std::vector<int>{ 1, 3 }));

    std::cout << "All tests passed" << std::endl;
}

int main() {
    test_symmetricDifference();

    std::vector<int> arr1 = { 1, 2, 3, 4 };
    std::vector<int> arr2 = { 3, 4, 5, 6 };
    auto result = symmetricDifference(arr1, arr2);

    for (int x : result) {
        std::cout << x << ' ';
    }
    std::cout << std::endl;

    return 0;
}
