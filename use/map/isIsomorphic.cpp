#include <iostream>
#include <string>
#include <cassert>
#include <map>

bool isIsomorphic(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) {
        return false;
    }

    std::map<char, char> map1;
    std::map<char, char> map2;

    for (int i = 0; i < s.size(); i++) {
        if (map1.find(s[i]) != map1.end() && map1[s[i]] != t[i]) {
            return false;
        }

        if (map2.find(t[i]) != map2.end() && map2[t[i]] != s[i]) {
            return false;
        }

        map1[s[i]] = t[i];
        map2[t[i]] = s[i];
    }

    return true;
}

void test_isIsomorphic() {
    assert(isIsomorphic("egg", "add") == true);
    assert(isIsomorphic("foo", "bar") == false);
    assert(isIsomorphic("paper", "title") == true);
    assert(isIsomorphic("ab", "aa") == false);
    assert(isIsomorphic("", "") == true);
    assert(isIsomorphic("abc", "def") == true);
    assert(isIsomorphic("abc", "ab") == false);

    std::cout << "All tests passed" << std::endl;
}

int main() {
    test_isIsomorphic();

    std::cout << isIsomorphic("egg", "add") << '\n';
    std::cout << isIsomorphic("foo", "bar") << '\n';
    std::cout << isIsomorphic("paper", "title") << '\n';

    return 0;
}
