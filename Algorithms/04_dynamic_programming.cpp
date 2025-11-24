#include<iostream>
#include<climits>
#include<algorithm>
using namespace std;

// ===== FIBONACCI WITH MEMOIZATION =====
// Dynamic Programming approach to avoid redundant calculations
// Time Complexity: O(n)
// Space Complexity: O(n)

int fibonacciMemo(int n, int memo[]){
    // Base cases
    if(n == 0) return 0;
    if(n == 1) return 1;
    
    // Check if already calculated
    if(memo[n] != -1){
        return memo[n];
    }
    
    // Calculate and store in memo array
    memo[n] = fibonacciMemo(n-1, memo) + fibonacciMemo(n-2, memo);
    return memo[n];
}

// Tabulation approach (Bottom-up)
int fibonacciTabulation(int n){
    if(n == 0) return 0;
    if(n == 1) return 1;
    
    int dp[n+1];
    dp[0] = 0;
    dp[1] = 1;
    
    // Build table bottom-up
    for(int i = 2; i <= n; i++){
        dp[i] = dp[i-1] + dp[i-2];
    }
    
    return dp[n];
}

// ===== 0/1 KNAPSACK PROBLEM =====
// Given weights and values of n items, put items in knapsack of capacity W
// to get maximum total value
// Time Complexity: O(n * W)
// Space Complexity: O(n * W)

int knapsack(int weights[], int values[], int n, int capacity){
    // dp[i][w] = maximum value with first i items and capacity w
    int dp[n+1][capacity+1];
    
    // Initialize: 0 items or 0 capacity = 0 value
    for(int i = 0; i <= n; i++){
        for(int w = 0; w <= capacity; w++){
            if(i == 0 || w == 0){
                dp[i][w] = 0;
            }
            // If current item weight <= capacity
            else if(weights[i-1] <= w){
                // Max of: include item or exclude item
                dp[i][w] = max(values[i-1] + dp[i-1][w - weights[i-1]], 
                              dp[i-1][w]);
            }
            // If current item too heavy
            else{
                dp[i][w] = dp[i-1][w];  // Don't include
            }
        }
    }
    
    return dp[n][capacity];
}

// ===== LONGEST COMMON SUBSEQUENCE (LCS) =====
// Find length of longest subsequence common to both strings
// Time Complexity: O(m * n)
// Space Complexity: O(m * n)

int longestCommonSubsequence(string str1, string str2){
    int m = str1.length();
    int n = str2.length();
    
    // dp[i][j] = LCS length of str1[0...i-1] and str2[0...j-1]
    int dp[m+1][n+1];
    
    // Build LCS table bottom-up
    for(int i = 0; i <= m; i++){
        for(int j = 0; j <= n; j++){
            // Empty string
            if(i == 0 || j == 0){
                dp[i][j] = 0;
            }
            // Characters match
            else if(str1[i-1] == str2[j-1]){
                dp[i][j] = dp[i-1][j-1] + 1;
            }
            // Characters don't match
            else{
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
            }
        }
    }
    
    return dp[m][n];
}

// ===== COIN CHANGE PROBLEM =====
// Find minimum number of coins to make amount
// Time Complexity: O(n * amount)
// Space Complexity: O(amount)

int coinChange(int coins[], int n, int amount){
    // dp[i] = minimum coins needed to make amount i
    int dp[amount + 1];
    
    // Initialize with infinity (impossible)
    for(int i = 0; i <= amount; i++){
        dp[i] = INT_MAX;
    }
    
    // Base case: 0 amount needs 0 coins
    dp[0] = 0;
    
    // For each amount from 1 to target
    for(int i = 1; i <= amount; i++){
        // Try each coin
        for(int j = 0; j < n; j++){
            if(coins[j] <= i && dp[i - coins[j]] != INT_MAX){
                dp[i] = min(dp[i], dp[i - coins[j]] + 1);
            }
        }
    }
    
    return (dp[amount] == INT_MAX) ? -1 : dp[amount];
}

// ===== LONGEST INCREASING SUBSEQUENCE (LIS) =====
// Find length of longest strictly increasing subsequence
// Time Complexity: O(n²)
// Space Complexity: O(n)

int longestIncreasingSubsequence(int arr[], int n){
    // dp[i] = length of LIS ending at index i
    int dp[n];
    
    // Initialize: each element is a subsequence of length 1
    for(int i = 0; i < n; i++){
        dp[i] = 1;
    }
    
    // For each element
    for(int i = 1; i < n; i++){
        // Check all previous elements
        for(int j = 0; j < i; j++){
            // If current > previous and including it increases length
            if(arr[i] > arr[j] && dp[i] < dp[j] + 1){
                dp[i] = dp[j] + 1;
            }
        }
    }
    
    // Find maximum LIS length
    int maxLength = 0;
    for(int i = 0; i < n; i++){
        maxLength = max(maxLength, dp[i]);
    }
    
    return maxLength;
}

// ===== MATRIX CHAIN MULTIPLICATION =====
// Find minimum cost to multiply chain of matrices
// Time Complexity: O(n³)
// Space Complexity: O(n²)

int matrixChainMultiplication(int dimensions[], int n){
    // n = number of matrices
    // dp[i][j] = minimum cost to multiply matrices from i to j
    int dp[n][n];
    
    // Cost is 0 for single matrix
    for(int i = 0; i < n; i++){
        dp[i][i] = 0;
    }
    
    // L is chain length
    for(int L = 2; L < n; L++){
        for(int i = 1; i < n - L + 1; i++){
            int j = i + L - 1;
            dp[i][j] = INT_MAX;
            
            // Try all possible split points
            for(int k = i; k < j; k++){
                int cost = dp[i][k] + dp[k+1][j] + 
                          dimensions[i-1] * dimensions[k] * dimensions[j];
                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }
    
    return dp[1][n-1];
}

// ===== EDIT DISTANCE (Levenshtein Distance) =====
// Minimum operations to convert str1 to str2
// Operations: Insert, Delete, Replace
// Time Complexity: O(m * n)
// Space Complexity: O(m * n)

int editDistance(string str1, string str2){
    int m = str1.length();
    int n = str2.length();
    
    // dp[i][j] = edit distance of str1[0...i-1] and str2[0...j-1]
    int dp[m+1][n+1];
    
    // Base cases
    for(int i = 0; i <= m; i++){
        dp[i][0] = i;   // Delete all characters
    }
    for(int j = 0; j <= n; j++){
        dp[0][j] = j;   // Insert all characters
    }
    
    // Fill table
    for(int i = 1; i <= m; i++){
        for(int j = 1; j <= n; j++){
            // Characters match - no operation needed
            if(str1[i-1] == str2[j-1]){
                dp[i][j] = dp[i-1][j-1];
            }
            // Characters don't match - try all operations
            else{
                dp[i][j] = 1 + min({
                    dp[i-1][j],      // Delete from str1
                    dp[i][j-1],      // Insert in str1
                    dp[i-1][j-1]     // Replace in str1
                });
            }
        }
    }
    
    return dp[m][n];
}

int main(){
    cout<<"========== DYNAMIC PROGRAMMING =========="<<endl;
    
    // Fibonacci with Memoization
    cout<<"\n--- Fibonacci (Memoization) ---"<<endl;
    int n = 10;
    int memo[n+1];
    for(int i = 0; i <= n; i++) memo[i] = -1;
    cout<<"Fibonacci("<<n<<") = "<<fibonacciMemo(n, memo)<<endl;
    cout<<"Fibonacci("<<n<<") [Tabulation] = "<<fibonacciTabulation(n)<<endl;
    
    // 0/1 Knapsack
    cout<<"\n--- 0/1 Knapsack ---"<<endl;
    int values[] = {60, 100, 120};
    int weights[] = {10, 20, 30};
    int capacity = 50;
    int itemCount = sizeof(values)/sizeof(values[0]);
    cout<<"Maximum value in knapsack: "<<knapsack(weights, values, itemCount, capacity)<<endl;
    
    // Longest Common Subsequence
    cout<<"\n--- Longest Common Subsequence ---"<<endl;
    string str1 = "AGGTAB";
    string str2 = "GXTXAYB";
    cout<<"LCS of \""<<str1<<"\" and \""<<str2<<"\" length: "<<longestCommonSubsequence(str1, str2)<<endl;
    
    // Coin Change
    cout<<"\n--- Coin Change ---"<<endl;
    int coins[] = {1, 2, 5};
    int coinCount = sizeof(coins)/sizeof(coins[0]);
    int amount = 11;
    cout<<"Minimum coins for amount "<<amount<<": "<<coinChange(coins, coinCount, amount)<<endl;
    
    // Longest Increasing Subsequence
    cout<<"\n--- Longest Increasing Subsequence ---"<<endl;
    int arr[] = {10, 9, 2, 5, 3, 7, 101, 18};
    int arrSize = sizeof(arr)/sizeof(arr[0]);
    cout<<"LIS length: "<<longestIncreasingSubsequence(arr, arrSize)<<endl;
    
    // Edit Distance
    cout<<"\n--- Edit Distance ---"<<endl;
    string s1 = "sunday";
    string s2 = "saturday";
    cout<<"Edit distance between \""<<s1<<"\" and \""<<s2<<"\": "<<editDistance(s1, s2)<<endl;
    
    return 0;
}

/*
Concepts Learned:
1. Dynamic Programming (DP) solves problems by breaking into overlapping subproblems
2. Two approaches: Memoization (top-down) and Tabulation (bottom-up)
3. Memoization: Store results of expensive function calls
4. Tabulation: Build table iteratively from bottom up
5. DP applicable when: Optimal substructure + Overlapping subproblems
6. Optimal substructure: Optimal solution contains optimal solutions to subproblems
7. Overlapping subproblems: Same subproblems solved multiple times
8. DP trades space for time (stores intermediate results)

Key Points To Remember:
1. Identify if problem has optimal substructure
2. Identify overlapping subproblems
3. Define state: What does dp[i] or dp[i][j] represent?
4. Write recurrence relation
5. Identify base cases
6. Memoization easier to write, tabulation more efficient
7. Space can often be optimized (rolling array technique)

Common DP Patterns:
1. 1D DP: Fibonacci, Climbing Stairs, House Robber
2. 2D DP: Knapsack, LCS, Edit Distance
3. Subsequence: LIS, LCS
4. String: Edit Distance, Palindrome problems
5. Grid: Unique Paths, Minimum Path Sum
6. Partition: Subset Sum, Partition Equal Subset

Problem Categories:
Pattern              | Examples
---------------------|------------------------------------------
Fibonacci Variants   | Climbing Stairs, Decode Ways
Knapsack Problems    | 0/1 Knapsack, Coin Change, Partition
String Matching      | LCS, Edit Distance, Palindrome
Grid/Matrix          | Unique Paths, Min Path Sum, Triangle
Subsequence          | LIS, Maximum Subarray Sum
Decision Making      | Buy/Sell Stock, House Robber

Time/Space Complexity:
Problem                  | Time      | Space
-------------------------|-----------|----------
Fibonacci (Memo)         | O(n)      | O(n)
0/1 Knapsack             | O(n*W)    | O(n*W)
LCS                      | O(m*n)    | O(m*n)
Coin Change              | O(n*amt)  | O(amt)
LIS                      | O(n²)     | O(n)
Edit Distance            | O(m*n)    | O(m*n)

Interview Tips:
- Recognize DP problems: "optimal", "minimum/maximum", "count ways"
- Start with recursive solution, then add memoization
- Draw small examples to understand pattern
- Define state clearly before coding
- Practice 1D and 2D DP problems separately
- Know space optimization techniques
- Common problems: Climbing Stairs, Coin Change, LIS, LCS, Edit Distance
- Understand when to use DP vs Greedy
*/
