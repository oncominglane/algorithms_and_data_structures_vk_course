#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <cassert>

using namespace std;

// 1. Longest contiguous strictly increasing sequence: O(n) time, O(1) space.
// Extend the current run when the next value is larger; otherwise start again.
size_t longestIncreasingRun(const vector<int>& nums)
{
    if (nums.empty()) return 0;
    size_t current = 1;
    size_t longest = 1;
    for (size_t i = 1; i < nums.size(); i++)
    {
        if (nums[i] > nums[i - 1]) current++;
        else current = 1;
        longest = max(longest, current);
    }
    return longest;
}

// 2. Pascal's triangle: O(n^2) time and O(n^2) output space.
// Each interior value is the sum of the two values above it.
// Throw if a value cannot be represented by unsigned long long.
vector<vector<unsigned long long>> pascalTriangle(int n)
{
    vector<vector<unsigned long long>> triangle;
    for (int i = 0; i < n; i++)
    {
        vector<unsigned long long> row(static_cast<size_t>(i) + 1, 1);
        for (int j = 1; j < i; j++)
        {
            auto left = triangle.back()[j - 1];
            auto right = triangle.back()[j];
            if (left > numeric_limits<unsigned long long>::max() - right)
                throw overflow_error("Pascal triangle value is too large");
            row[j] = left + right;
        }
        triangle.push_back(row);
    }
    return triangle;
}

// 3. Coin change: O(amount * coins.size()) time, O(amount) space.
// dp[sum] is the minimum count; try each positive coin as the last one.
// Nonpositive denominations are ignored, and negative amounts return -1.
int coinChange(const vector<int>& coins, int amount)
{
    if (amount < 0) return -1;
    vector<int> dp(static_cast<size_t>(amount) + 1, -1);
    dp[0] = 0;
    for (size_t sum = 1; sum < dp.size(); sum++)
    {
        for (int coin : coins)
        {
            if (coin <= 0 || static_cast<size_t>(coin) > sum) continue;
            int previous = dp[sum - static_cast<size_t>(coin)];
            if (previous != -1 && (dp[sum] == -1 || previous + 1 < dp[sum]))
                dp[sum] = previous + 1;
        }
    }
    return dp[amount];
}

// 4. Longest palindromic substring: O(n^2) time, O(1) extra space,
// excluding the returned string. Expand around odd and even centers.
// If several longest substrings exist, return the first one.
string longestPalindrome(const string& s)
{
    size_t bestStart = 0;
    size_t bestLength = 0;
    for (size_t center = 0; center < s.size(); center++)
    {
        for (size_t rightStart = center; rightStart <= center + 1; rightStart++)
        {
            size_t left = center;
            size_t right = rightStart;
            while (right < s.size() && s[left] == s[right])
            {
                size_t length = right - left + 1;
                if (length > bestLength || (length == bestLength && left < bestStart))
                {
                    bestStart = left;
                    bestLength = length;
                }
                if (left == 0) break;
                left--;
                right++;
            }
        }
    }
    return s.substr(bestStart, bestLength);
}

int main()
{
    // 1
    assert(longestIncreasingRun({3, 2, 8, 9, 5, 10}) == 3);
    assert(longestIncreasingRun({1, 2, 7, 9, 0, 10}) == 4);
    assert(longestIncreasingRun({8, 8, 8, 8}) == 1);
    assert(longestIncreasingRun({}) == 0);
    assert(longestIncreasingRun({5, 4, 3}) == 1);

    // 2
    assert((pascalTriangle(5) == vector<vector<unsigned long long>>{
        {1}, {1, 1}, {1, 2, 1}, {1, 3, 3, 1}, {1, 4, 6, 4, 1}}));
    assert(pascalTriangle(0).empty());
    assert((pascalTriangle(1) == vector<vector<unsigned long long>>{{1}}));
    bool overflow = false;
    try { pascalTriangle(69); }
    catch (const overflow_error&) { overflow = true; }
    assert(overflow);

    // 3
    assert(coinChange({1, 2, 5}, 11) == 3);
    assert(coinChange({2}, 3) == -1);
    assert(coinChange({1, 3, 4}, 6) == 2);
    assert(coinChange({}, 0) == 0);
    assert(coinChange({}, 1) == -1);
    assert(coinChange({0, -1, 2}, 4) == 2);
    assert(coinChange({1}, -1) == -1);

    // 4
    assert(longestPalindrome("babad") == "bab");
    assert(longestPalindrome("cbbd") == "bb");
    assert(longestPalindrome("racecar") == "racecar");
    assert(longestPalindrome("abcd") == "a");
    assert(longestPalindrome("").empty());
    assert(longestPalindrome("aaaa") == "aaaa");

    cout << "All tests passed!" << endl;
    return 0;
}
