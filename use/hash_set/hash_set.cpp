
#include <iostream>
#include <vector>
#include <list>
#include <functional>
#include <cstddef>
#include <cassert>

template <
    typename T,
    typename Hash = std::hash<T>
>
class HashSet {
private:
    using Element = T;
    using Bucket = std::list<Element>;

    std::vector<Bucket> table;
    Hash hasher;
    size_t num_buckets;

    size_t getBucketIndex(const T& element) const {
        return hasher(element) % num_buckets;
    }

public:
    explicit HashSet(size_t initial_buckets = 101)
        : table(initial_buckets == 0 ? 101 : initial_buckets),
        num_buckets(initial_buckets == 0 ? 101 : initial_buckets) {
    }

    void insert(const T& element) {
        if (contains(element)) {
            return;
        }

        size_t index = getBucketIndex(element);
        table[index].push_back(element);
    }

    bool contains(const T& element) const {
        size_t index = getBucketIndex(element);

        for (const auto& item : table[index]) {
            if (item == element) {
                return true;
            }
        }

        return false;
    }

    void remove(const T& element) {
        size_t index = getBucketIndex(element);
        table[index].remove(element);
    }
};

int main() {
    HashSet<int> set;

    set.insert(10);
    set.insert(20);
    set.insert(10);

    assert(set.contains(10));
    assert(set.contains(20));

    set.remove(10);

    assert(!set.contains(10));
    assert(set.contains(20));

    std::cout << "All tests passed\n";

    return 0;
}
