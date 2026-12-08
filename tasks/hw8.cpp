#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <optional>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

// 1. Maximum sum of a subarray of length k: O(n) time and O(n) space.
// A window sum is the difference of the prefix sums at its endpoints.
// An empty window or a window longer than the array is invalid.
optional<long long> maxSubarraySum(const vector<int>& arr, size_t k)
{
    if (k == 0 || k > arr.size()) return nullopt;
    vector<long long> prefix(arr.size() + 1, 0);
    for (size_t i = 0; i < arr.size(); i++)
        prefix[i + 1] = prefix[i] + arr[i];

    long long best = prefix[k];
    for (size_t end = k + 1; end <= arr.size(); end++)
        best = max(best, prefix[end] - prefix[end - k]);
    return best;
}

// 2. Count subarrays with sum k: O(n) expected time and O(n) space.
// For each prefix sum, count earlier prefixes equal to prefix - k.
long long subarraySumCount(const vector<int>& nums, long long k)
{
    unordered_map<long long, long long> frequency;
    frequency[0] = 1;
    long long prefix = 0;
    long long count = 0;
    for (int value : nums)
    {
        prefix += value;
        // Avoid overflow when the required earlier prefix is outside long long.
        if (!((k > 0 && prefix < numeric_limits<long long>::min() + k) ||
              (k < 0 && prefix > numeric_limits<long long>::max() + k)))
        {
            auto it = frequency.find(prefix - k);
            if (it != frequency.end()) count += it->second;
        }
        frequency[prefix]++;
    }
    return count;
}

// 3. Longest balanced binary subarray: O(n) expected time and O(n) space.
// Treat 0 as -1; equal prefix sums bound a subarray with equal counts.
// Store the earliest position of each sum to maximize the length.
size_t longestBalancedSubarray(const vector<int>& nums)
{
    unordered_map<long long, size_t> firstPosition;
    firstPosition[0] = 0;
    long long prefix = 0;
    size_t best = 0;
    for (size_t i = 0; i < nums.size(); i++)
    {
        prefix += nums[i] == 0 ? -1 : 1;
        auto [it, inserted] = firstPosition.emplace(prefix, i + 1);
        if (!inserted) best = max(best, i + 1 - it->second);
    }
    return best;
}

// 4. Index of a minimum in a rotated sorted array: O(log n) time for
// distinct values, O(n) worst case with duplicates, and O(1) space.
// Equal endpoints cannot identify the sorted half, so shrink the range.
optional<size_t> rotationIndex(const vector<int>& nums)
{
    if (nums.empty()) return nullopt;
    size_t left = 0;
    size_t right = nums.size() - 1;
    while (left < right)
    {
        size_t mid = left + (right - left) / 2;
        if (nums[mid] > nums[right]) left = mid + 1;
        else if (nums[mid] < nums[right]) right = mid;
        else right--;
    }
    return left;
}

// 5. Parentheses balance: O(n) time and O(1) space.
// Each prefix must have at least as many '(' as ')'; final balance is zero.
// Characters other than '(' and ')' are rejected.
bool isBalanced(const string& s)
{
    size_t balance = 0;
    for (char ch : s)
    {
        if (ch == '(') balance++;
        else if (ch == ')')
        {
            if (balance == 0) return false;
            balance--;
        }
        else return false;
    }
    return balance == 0;
}

int main()
{
    // 1
    assert(maxSubarraySum({1, 4, 2, 10, 2, 3}, 3) == 16);
    assert(maxSubarraySum({-5, -2, -3}, 2) == -5);
    assert(maxSubarraySum({1, 2, 3}, 3) == 6);
    assert(maxSubarraySum({2147483647, 2147483647}, 2) == 4294967294LL);
    assert(!maxSubarraySum({}, 1));
    assert(!maxSubarraySum({1}, 0));
    assert(!maxSubarraySum({1}, 2));

    // 2
    assert(subarraySumCount({1, 1, 1}, 2) == 2);
    assert(subarraySumCount({1, -1, 0}, 0) == 3);
    assert(subarraySumCount({0, 0, 0}, 0) == 6);
    assert(subarraySumCount({}, 0) == 0);
    assert(subarraySumCount({2147483647, 2147483647}, 4294967294LL) == 1);

    // 3
    assert(longestBalancedSubarray({0, 1}) == 2);
    assert(longestBalancedSubarray({0, 1, 0}) == 2);
    assert(longestBalancedSubarray({0, 0, 1, 0, 1, 1, 0}) == 6);
    assert(longestBalancedSubarray({1, 1, 1}) == 0);
    assert(longestBalancedSubarray({}) == 0);

    // 4
    assert(rotationIndex({4, 5, 6, 1, 2, 3}) == 3);
    assert(rotationIndex({1, 2, 3}) == 0);
    assert(rotationIndex({2, 3, 1}) == 2);
    assert(rotationIndex({1}) == 0);
    assert(rotationIndex({2, 2, 2, 0, 1, 2}) == 3);
    assert(!rotationIndex({}));

    // 5
    assert(isBalanced("(()())"));
    assert(isBalanced(""));
    assert(!isBalanced("())("));
    assert(!isBalanced("(("));
    assert(!isBalanced("(a)"));

    cout << "All tests passed!" << endl;
    return 0;
}
