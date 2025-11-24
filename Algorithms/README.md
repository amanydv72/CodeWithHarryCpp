# Algorithms Implementation

This folder contains comprehensive implementations of fundamental algorithms in C++ with detailed comments, complexity analysis, and practical examples.

## Files Included

### 01_sorting_algorithms.cpp
**Sorting Algorithms** - Arrange elements in specific order
- **Bubble Sort**: O(n²) - Simple, stable, in-place
- **Selection Sort**: O(n²) - In-place, not stable
- **Insertion Sort**: O(n²) worst, O(n) best - Good for small/nearly sorted arrays
- **Merge Sort**: O(n log n) - Stable, divide & conquer, needs O(n) space
- **Quick Sort**: O(n log n) average, O(n²) worst - Fast in practice, in-place

### 02_searching_algorithms.cpp
**Searching Algorithms** - Find element's position in collection
- **Linear Search**: O(n) - Works on unsorted arrays
- **Binary Search** (Iterative & Recursive): O(log n) - Requires sorted array
- **Jump Search**: O(√n) - Compromise between linear and binary
- **Interpolation Search**: O(log log n) uniform, O(n) worst - For uniformly distributed data

### 03_recursion.cpp
**Recursion Examples** - Function calling itself
- **Factorial**: O(n) - Classic recursion example
- **Fibonacci**: O(2^n) recursive, O(n) iterative
- **GCD**: O(log n) - Euclidean algorithm
- **Power**: O(log n) optimized - Fast exponentiation
- **Tower of Hanoi**: O(2^n) - Classic problem
- **Sum of Digits**: O(log n)
- **Palindrome Check**: O(n)

### 04_dynamic_programming.cpp
**Dynamic Programming** - Optimization technique using memoization/tabulation
- **Fibonacci** (Memoization & Tabulation): O(n)
- **0/1 Knapsack**: O(n × W) - Maximum value with weight limit
- **Longest Common Subsequence (LCS)**: O(m × n)
- **Coin Change**: O(n × amount) - Minimum coins
- **Longest Increasing Subsequence (LIS)**: O(n²)
- **Matrix Chain Multiplication**: O(n³)
- **Edit Distance**: O(m × n) - Minimum operations to transform string

## How to Compile and Run

```bash
# Compile
g++ filename.cpp -o output

# Run
./output     # Linux/Mac
output.exe   # Windows
```

## Learning Path

1. **Sorting** - Fundamental skill, understand different approaches
2. **Searching** - Essential for optimization, master binary search
3. **Recursion** - Foundation for trees, graphs, divide & conquer
4. **Dynamic Programming** - Advanced optimization technique

## Algorithm Complexity Comparison

### Sorting Algorithms
| Algorithm | Best | Average | Worst | Space | Stable |
|-----------|------|---------|-------|-------|--------|
| Bubble | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Selection | O(n²) | O(n²) | O(n²) | O(1) | No |
| Insertion | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Merge | O(n log n) | O(n log n) | O(n log n) | O(n) | Yes |
| Quick | O(n log n) | O(n log n) | O(n²) | O(log n) | No |

### Searching Algorithms
| Algorithm | Time Complexity | Space | Requirement |
|-----------|----------------|-------|-------------|
| Linear | O(n) | O(1) | None |
| Binary | O(log n) | O(1) iterative | Sorted array |
| Jump | O(√n) | O(1) | Sorted array |
| Interpolation | O(log log n)* | O(1) | Sorted, uniform |

*Uniform distribution

### Dynamic Programming Problems
| Problem | Time | Space | Category |
|---------|------|-------|----------|
| Fibonacci | O(n) | O(n) | Basic DP |
| Knapsack | O(n×W) | O(n×W) | Optimization |
| LCS | O(m×n) | O(m×n) | String |
| Coin Change | O(n×amt) | O(amt) | Counting |
| LIS | O(n²) | O(n) | Subsequence |

## Key Concepts

### Sorting
- **Comparison-based**: Compare elements to determine order
- **Stable**: Maintains relative order of equal elements
- **In-place**: Uses O(1) extra space
- **Divide and Conquer**: Break into subproblems (Merge, Quick)

### Searching
- **Linear**: Sequential check, works on any array
- **Binary**: Divide and conquer, requires sorted array
- **Hashing**: O(1) average search (not covered here)

### Recursion
- **Base case**: Stops recursion
- **Recursive case**: Calls itself with simpler input
- **Stack space**: Each call uses memory
- **Tail recursion**: Can be optimized

### Dynamic Programming
- **Optimal Substructure**: Solution contains optimal subsolutions
- **Overlapping Subproblems**: Same problems solved multiple times
- **Memoization**: Top-down, store results
- **Tabulation**: Bottom-up, build table

## When to Use What

### Sorting
- **Small array**: Insertion Sort
- **Large array**: Quick Sort or Merge Sort
- **Need stable**: Merge Sort
- **Limited memory**: Quick Sort (in-place)
- **Nearly sorted**: Insertion Sort

### Searching
- **Unsorted**: Linear Search
- **Sorted, large**: Binary Search
- **Sorted, jump cost low**: Jump Search
- **Sorted, uniform distribution**: Interpolation Search

### Problem-Solving
- **Overlapping subproblems**: Dynamic Programming
- **Optimal substructure + No overlap**: Greedy
- **Try all possibilities**: Recursion/Backtracking
- **Fixed constraints**: Divide and Conquer

## Interview Preparation

### Most Important Topics
1. Binary Search and variations
2. Merge Sort and Quick Sort
3. Recursion and backtracking
4. Dynamic Programming basics

### Common Interview Questions
1. Implement binary search
2. Sort an array using merge/quick sort
3. Find nth Fibonacci number (optimal)
4. Solve 0/1 Knapsack problem
5. Find Longest Common Subsequence
6. Coin change problem
7. Reverse linked list (recursion)
8. Tower of Hanoi

### Tips for Interviews
- Explain your approach before coding
- Start with brute force, then optimize
- Analyze time and space complexity
- Handle edge cases
- Test with examples
- Know trade-offs between algorithms

## Real-World Applications

- **Sorting**: Database indexing, search results ranking
- **Binary Search**: Dictionary lookup, version control (git bisect)
- **Recursion**: File system traversal, parsing
- **Dynamic Programming**: Bioinformatics, resource allocation, optimization

## Practice Resources

1. Master binary search and its variations
2. Implement sorting algorithms from scratch
3. Solve DP problems on LeetCode/Codeforces
4. Practice recursion with tree problems
5. Understand when to use which algorithm

All implementations include detailed comments, complexity analysis, and practical examples to help you master these fundamental algorithms.
