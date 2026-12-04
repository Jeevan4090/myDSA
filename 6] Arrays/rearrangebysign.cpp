#include <vector>
using namespace std;

class Solution {
public:
    // Approach 1: Two Separate Vectors (Brute / Explicit Partition)
    // Time: O(n) | Space: O(n)
    vector<int> rearrangeArray_two_arrays(vector<int>& nums) {
        vector<int> pos, neg;
        for (int x : nums) {
            if (x > 0) pos.push_back(x);
            else neg.push_back(x);
        }

        vector<int> res;
        res.reserve(nums.size());
        for (size_t i = 0; i < pos.size(); ++i) {
            res.push_back(pos[i]);
            res.push_back(neg[i]);
        }
        return res;
    }

    // Approach 2: Single-Pass Two-Pointer Placement (Optimal)
    // Positive numbers -> even indices (0, 2, 4, ...)
    // Negative numbers -> odd indices  (1, 3, 5, ...)
    // Time: O(n) | Space: O(n)
    vector<int> rearrangeArray(vector<int>& nums) {
        int n = nums.size();
        vector<int> res(n);
        int posIdx = 0, negIdx = 1;

        for (int num : nums) {
            if (num > 0) {
                res[posIdx] = num;
                posIdx += 2;
            } else {
                res[negIdx] = num;
                negIdx += 2;
            }
        }
        return res;
    }
};