#include <iostream>
#include <string>
#include <cassert>
#include <map>

int firstUniqueChar(const std::string& s) {
    std::map<char, int> frequency;

    for (int i = 0; i < s.size(); i++) {
        frequency[s[i]]++;
    }

    for (int i = 0; i < s.size(); i++) {
        if (frequency[s[i]] == 1) {
            return i;
        }
    }

    return -1;
}

void test_firstUniqueChar() {
    assert(firstUniqueChar("leetcode") == 0);
    assert(firstUniqueChar("loveleetcode") == 2);
    assert(firstUniqueChar("aabb") == -1);
    assert(firstUniqueChar("aabbc") == 4);
}

int main() {
    test_firstUniqueChar();

    std::string s = "leetcode";
    std::cout << firstUniqueChar(s) << '\n';

    std::string s2 = "loveleetcode";
    std::cout << firstUniqueChar(s2) << '\n';

    return 0;
}
