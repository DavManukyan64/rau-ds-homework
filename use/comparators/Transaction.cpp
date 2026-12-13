#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <cassert>

class Transaction {
public:
    std::string category;
    double amount;
    int timestamp;

    Transaction(std::string cat, double amt, int ts)
        : category(cat), amount(amt), timestamp(ts) {
    }

    bool operator<(const Transaction& other) const {
        if (category != other.category) {
            return category < other.category;
        }
        return timestamp < other.timestamp;
    }
};

class TransactionManager {
private:
    std::map<std::string, std::set<Transaction>> data;

public:
    void addTransaction(const Transaction& t) {
        data[t.category].insert(t);
    }

    double getTotalByCategory(const std::string& category) const {
        auto it = data.find(category);
        if (it == data.end()) {
            return 0.0;
        }

        double total = 0.0;
        for (const auto& t : it->second) {
            total += t.amount;
        }
        return total;
    }

    double getTotalByCategoryInTimeRange(const std::string& category, int start, int end) const {
        if (start > end) {
            return 0.0;
        }

        auto it = data.find(category);
        if (it == data.end()) {
            return 0.0;
        }

        const auto& s = it->second;
        auto low = s.lower_bound(Transaction(category, 0.0, start));
        auto high = s.upper_bound(Transaction(category, 0.0, end));

        double total = 0.0;
        for (auto cur = low; cur != high; ++cur) {
            total += cur->amount;
        }
        return total;
    }

    std::vector<std::string> getAllCategories() const {
        std::vector<std::string> categories;
        for (const auto& pair : data) {
            categories.push_back(pair.first);
        }
        return categories;
    }
};

void test_TransactionManager() {
    TransactionManager manager;
    manager.addTransaction(Transaction("Food", 50.0, 1000));
    manager.addTransaction(Transaction("Transport", 20.0, 1001));
    manager.addTransaction(Transaction("Food", 30.0, 1002));
    manager.addTransaction(Transaction("Food", 25.0, 1500));

    assert(manager.getTotalByCategory("Food") == 105.0);
    assert(manager.getTotalByCategory("Transport") == 20.0);
    assert(manager.getTotalByCategory("Unknown") == 0.0);

    assert(manager.getTotalByCategoryInTimeRange("Food", 1000, 1002) == 80.0);
    assert(manager.getTotalByCategoryInTimeRange("Unknown", 1000, 2000) == 0.0);

    auto categories = manager.getAllCategories();
    assert(categories.size() == 2);
    assert(categories[0] == "Food");
    assert(categories[1] == "Transport");

    std::cout << "All tests passed" << std::endl;
}

int main() {
    test_TransactionManager();

    TransactionManager manager;
    manager.addTransaction(Transaction("Food", 50.0, 1000));
    manager.addTransaction(Transaction("Transport", 20.0, 1001));
    manager.addTransaction(Transaction("Food", 30.0, 1002));
    manager.addTransaction(Transaction("Food", 25.0, 1500));

    std::cout << manager.getTotalByCategory("Food") << '\n';
    std::cout << manager.getTotalByCategoryInTimeRange("Food", 1000, 1002) << '\n';

    auto categories = manager.getAllCategories();
    for (int i = 0; i < categories.size(); i++) {
        std::cout << categories[i] << ' ';
    }
    std::cout << '\n';

    return 0;
}
