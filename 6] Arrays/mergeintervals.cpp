#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

class MergeIntervalsAllApproaches {
public:

    /* =========================================================================
     * APPROACH 1: Brute Force (Pairwise Merging)
     * =========================================================================
     * Idea:
     *   Repeatedly scan all pairs of intervals. Whenever two intervals overlap,
     *   merge them into one, remove the second, and restart the scan until no
     *   more merges are possible.
     *
     * Time Complexity:  O(N^2) - In the worst case, we merge one pair per full pass.
     * Space Complexity: O(N)   - To track visited/merged intervals (or in-place erase).
     * Verdict:          Too slow for large inputs (TLE), useful only for understanding.
     * ========================================================================= */
    vector<vector<int>> mergeBruteForce(vector<vector<int>>& intervals) {
        int n = intervals.size();
        vector<bool> merged(n, false);
        vector<vector<int>> ans;

        for (int i = 0; i < n; i++) {
            if (merged[i]) continue;

            int start = intervals[i][0];
            int end = intervals[i][1];

            // Keep scanning because merging an interval might expand [start, end]
            // enough to overlap with an earlier interval we already skipped.
            bool changed = true;
            while (changed) {
                changed = false;
                for (int j = i + 1; j < n; j++) {
                    if (merged[j]) continue;

                    // Two intervals [a, b] and [c, d] overlap iff:
                    // max(a, c) <= min(b, d)  <=>  a <= d && c <= b
                    if (start <= intervals[j][1] && intervals[j][0] <= end) {
                        start = min(start, intervals[j][0]);
                        end = max(end, intervals[j][1]);
                        merged[j] = true;
                        changed = true;
                    }
                }
            }
            ans.push_back({start, end});
        }
        return ans;
    }

    /* =========================================================================
     * APPROACH 2: Sorting + Linear Scan (Optimal & Standard Interview Solution)
     * =========================================================================
     * Idea:
     *   Sort intervals by start time. Overlapping intervals are now guaranteed
     *   to be adjacent. Maintain a result list and compare each interval with
     *   the last merged interval.
     *
     * Time Complexity:  O(N log N) - Dominated by sorting.
     * Space Complexity: O(log N)   - Auxiliary stack space for std::sort (excluding output).
     * Verdict:          Best general-purpose approach. Clean, fast, and standard.
     * ========================================================================= */
    vector<vector<int>> mergeSorting(vector<vector<int>>& intervals) {
        if (intervals.empty()) return {};

        // Sort primarily by start time (default vector<int> comparator)
        sort(intervals.begin(), intervals.end());

        vector<vector<int>> ans;
        ans.push_back(intervals[0]);

        for (int i = 1; i < intervals.size(); i++) {
            // If current interval's start <= last merged interval's end -> Overlap
            if (intervals[i][0] <= ans.back()[1]) {
                ans.back()[1] = max(ans.back()[1], intervals[i][1]);
            } else {
                ans.push_back(intervals[i]);
            }
        }
        return ans;
    }

    /* =========================================================================
     * APPROACH 3: Sorting + In-Place Two Pointers (O(1) Extra Space)
     * =========================================================================
     * Idea:
     *   Same as Approach 2, but instead of allocating a new `ans` vector, we
     *   overwrite the input `intervals` array in-place using a write pointer `idx`,
     *   then resize the vector at the end.
     *
     * Time Complexity:  O(N log N) - Dominated by sorting.
     * Space Complexity: O(log N)   - Sorting recursion stack only; O(1) auxiliary memory.
     * Verdict:          Best when mutating the input is allowed and memory is tight.
     * ========================================================================= */
    vector<vector<int>> mergeInPlace(vector<vector<int>>& intervals) {
        if (intervals.empty()) return {};

        sort(intervals.begin(), intervals.end());

        int idx = 0; // Points to the last valid merged interval in-place

        for (int i = 1; i < intervals.size(); i++) {
            if (intervals[i][0] <= intervals[idx][1]) {
                // Merge into intervals[idx]
                intervals[idx][1] = max(intervals[idx][1], intervals[i][1]);
            } else {
                // Move write pointer forward and copy non-overlapping interval
                idx++;
                intervals[idx] = intervals[i];
            }
        }

        // Trim unused trailing elements
        intervals.resize(idx + 1);
        return intervals;
    }

    /* =========================================================================
     * APPROACH 4: Sweep Line / Difference Array (TreeMap)
     * =========================================================================
     * Idea:
     *   Treat each interval [start, end] as +1 active interval at `start` and
     *   -1 active interval at `end`. Walk through sorted coordinates and track
     *   running sum (`active`). When `active` transitions 0 -> >0, a merged
     *   interval starts; when it drops back to 0, the merged interval ends.
     *
     * Note on Touching Intervals:
     *   If [1, 4] and [4, 5] must merge into [1, 5], process +1 before -1 at
     *   the same coordinate. Using `pair<int, int>` with -1 for start and +1 for
     *   end achieves this naturally in sorting, OR we can track separate maps.
     *
     * Time Complexity:  O(N log N) - Inserting 2N endpoints into map / sorting events.
     * Space Complexity: O(N)       - Storing 2N events.
     * Verdict:          Great for follow-ups like "Merge intervals from a stream"
     *                   or "Find max overlapping intervals at any point".
     * ========================================================================= */
    vector<vector<int>> mergeSweepLine(vector<vector<int>>& intervals) {
        // Event: {coordinate, type} where type = -1 for START, +1 for END.
        // Using -1 for START ensures that at coordinate 4, [4, 5] (start: -1)
        // is processed BEFORE [1, 4] (end: +1), merging touching intervals.
        vector<pair<int, int>> events;
        for (const auto& interval : intervals) {
            events.push_back({interval[0], -1}); // Interval starts
            events.push_back({interval[1], +1}); // Interval ends
        }

        sort(events.begin(), events.end());

        vector<vector<int>> ans;
        int active = 0;
        int currentStart = -1;

        for (const auto& [coord, type] : events) {
            if (active == 0) {
                currentStart = coord; // New merged interval begins
            }
            active += (type == -1) ? 1 : -1;
            if (active == 0) {
                ans.push_back({currentStart, coord}); // Merged interval closes
            }
        }
        return ans;
    }

    /* =========================================================================
     * APPROACH 5: Bucket / Coordinate Counting (Linear O(N + M) Time)
     * =========================================================================
     * Idea:
     *   When coordinate values are small and bounded (e.g., 0 <= start <= end <= 10^4,
     *   as in LeetCode 56), we can avoid O(N log N) sorting entirely.
     *   For each start coordinate `s`, record the farthest `end` coordinate seen
     *   starting at `s` (`maxEnd[s] = max(maxEnd[s], e)`). Then sweep from 0 to maxCoord.
     *
     * Time Complexity:  O(N + M) - Where M is the maximum coordinate value.
     * Space Complexity: O(M)     - Array of size M + 1.
     * Verdict:          Fastest possible (O(N)) when coordinate range M is small.
     * ========================================================================= */
    vector<vector<int>> mergeBucketLinear(vector<vector<int>>& intervals) {
        if (intervals.empty()) return {};

        int maxCoord = 0;
        for (const auto& interval : intervals) {
            maxCoord = max(maxCoord, interval[1]);
        }

        // maxEnd[s] stores the maximum end point for any interval starting at s.
        // Initialize with -1 to distinguish "no interval starts here" from [0, 0].
        vector<int> maxEnd(maxCoord + 1, -1);
        for (const auto& interval : intervals) {
            maxEnd[interval[0]] = max(maxEnd[interval[0]], interval[1]);
        }

        vector<vector<int>> ans;
        int start = -1, end = -1;

        for (int i = 0; i <= maxCoord; i++) {
            if (maxEnd[i] == -1) continue; // No interval starts at i

            if (start == -1) {
                // First interval encountered
                start = i;
                end = maxEnd[i];
            } else if (i <= end) {
                // Current start `i` overlaps with ongoing [start, end]
                end = max(end, maxEnd[i]);
            } else {
                // Gap found: finalize previous interval and start a new one
                ans.push_back({start, end});
                start = i;
                end = maxEnd[i];
            }
        }

        if (start != -1) {
            ans.push_back({start, end});
        }
        return ans;
    }
};

// Helper function to print intervals
void printIntervals(const string& label, const vector<vector<int>>& res) {
    cout << label << ": ";
    for (const auto& v : res) {
        cout << "[" << v[0] << "," << v[1] << "] ";
    }
    cout << "\n";
}

int main() {
    MergeIntervalsAllApproaches solver;
    vector<vector<int>> input = {{1, 3}, {2, 6}, {8, 10}, {15, 18}, {6, 7}};

    auto v1 = input, v2 = input, v3 = input, v4 = input, v5 = input;

    printIntervals("1. Brute Force   ", solver.mergeBruteForce(v1));
    printIntervals("2. Sorting       ", solver.mergeSorting(v2));
    printIntervals("3. In-Place      ", solver.mergeInPlace(v3));
    printIntervals("4. Sweep Line    ", solver.mergeSweepLine(v4));
    printIntervals("5. Bucket O(N+M) ", solver.mergeBucketLinear(v5));

    return 0;
}