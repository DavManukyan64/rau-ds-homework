#include <iostream>
#include <vector>
#include <string>
#include <cassert>
#include <map>
#include <algorithm>

std::vector<std::vector<std::string>> groupAnagrams(const std::vector<std::string>& words) {
    std::map<std::string, std::vector<std::string>> groups;
    std::vector<std::vector<std::string>> result;
    std::map<std::string, bool> added;

    for (int i = 0; i < words.size(); i++) {
        std::string key = words[i];
        std::sort(key.begin(), key.end());
        groups[key].push_back(words[i]);
    }

    for (int i = 0; i < words.size(); i++) {
        std::string key = words[i];
        std::sort(key.begin(), key.end());

        if (!added[key]) {
            result.push_back(groups[key]);
            added[key] = true;
        }
    }

    return result;
}
int main() {
    std::vector<std::string> words = { "eat", "tea", "tan", "ate", "nat", "bat" };
    auto result = groupAnagrams(words);

    for (int i = 0; i < result.size(); i++) {
        std::cout << "[ ";
        for (int j = 0; j < result[i].size(); j++) {
            std::cout << result[i][j] << " ";
        }
        std::cout << "]" << '\n';
    }

    return 0;
}
