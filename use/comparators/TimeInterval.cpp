#include <iostream>
#include <vector>
#include <set>
#include <cassert>

class TimeInterval {
public:
    int start;
    int end;

    TimeInterval(int s, int e) : start(s), end(e) {}

    bool operator<(const TimeInterval& other) const {
        return end <= other.start;
    }
};

std::vector<TimeInterval> getNonOverlapingIntervals(const std::vector<TimeInterval>& intervals) {
    std::set<TimeInterval> s;

    for (int i = 0; i < intervals.size(); i++) {
        s.insert(intervals[i]);
    }

    std::vector<TimeInterval> result;

    for (const auto& interval : s) {
        result.push_back(interval);
    }

    return result;
}

void test_getNonOverlapingIntervals() {
    std::vector<TimeInterval> intervals = {
        TimeInterval(60, 120),
        TimeInterval(100, 180),
        TimeInterval(200, 240)
    };

    auto merged = getNonOverlapingIntervals(intervals);
    assert(merged.size() == 2);
    assert(merged[0].start == 60 && merged[0].end == 120);
    assert(merged[1].start == 200 && merged[1].end == 240);

    std::cout << "All tests passed" << std::endl;
}

int main() {
    test_getNonOverlapingIntervals();

    std::vector<TimeInterval> intervals = {
        TimeInterval(60, 120),
        TimeInterval(100, 180),
        TimeInterval(200, 240)
    };

    auto merged = getNonOverlapingIntervals(intervals);

    for (int i = 0; i < merged.size(); i++) {
        std::cout << "(" << merged[i].start << "," << merged[i].end << ") ";
    }
    std::cout << '\n';

    return 0;
}
