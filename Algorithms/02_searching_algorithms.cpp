#include<iostream>
#include<cmath>
using namespace std;

// Display array
void displayArray(int arr[], int n){
    for(int i = 0; i < n; i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl;
}

// ===== LINEAR SEARCH =====
// Searches element by checking each element sequentially
// Time Complexity: O(n) - May need to check all elements
// Space Complexity: O(1)
// Works on both sorted and unsorted arrays
int linearSearch(int arr[], int n, int target){
    cout<<"\n--- Linear Search ---"<<endl;
    cout<<"Searching for "<<target<<" in: ";
    displayArray(arr, n);
    
    for(int i = 0; i < n; i++){
        cout<<"Checking index "<<i<<": "<<arr[i];
        
        if(arr[i] == target){
            cout<<" -> Found!"<<endl;
            return i;                       // Return index where found
        }
        cout<<" -> Not matched"<<endl;
    }
    
    return -1;                              // Not found
}

// ===== BINARY SEARCH (Iterative) =====
// Efficient search on SORTED arrays
// Repeatedly divides search interval in half
// Time Complexity: O(log n)
// Space Complexity: O(1)
// Only works on SORTED arrays
int binarySearchIterative(int arr[], int n, int target){
    cout<<"\n--- Binary Search (Iterative) ---"<<endl;
    cout<<"Searching for "<<target<<" in sorted array: ";
    displayArray(arr, n);
    
    int left = 0;
    int right = n - 1;
    int iteration = 1;
    
    while(left <= right){
        int mid = left + (right - left) / 2; // Prevents overflow
        
        cout<<"Iteration "<<iteration<<": left="<<left<<", mid="<<mid<<", right="<<right;
        cout<<" | arr[mid]="<<arr[mid]<<endl;
        
        if(arr[mid] == target){             // Found at middle
            cout<<"Found at index "<<mid<<endl;
            return mid;
        }
        
        if(arr[mid] < target){              // Target is in right half
            left = mid + 1;
            cout<<"Target > mid, searching right half"<<endl;
        }
        else{                               // Target is in left half
            right = mid - 1;
            cout<<"Target < mid, searching left half"<<endl;
        }
        
        iteration++;
    }
    
    return -1;                              // Not found
}

// ===== BINARY SEARCH (Recursive) =====
// Same logic as iterative but uses recursion
// Time Complexity: O(log n)
// Space Complexity: O(log n) - Due to recursion stack
int binarySearchRecursive(int arr[], int left, int right, int target, int depth = 1){
    if(left > right){                       // Base case: not found
        return -1;
    }
    
    int mid = left + (right - left) / 2;
    
    cout<<"Depth "<<depth<<": left="<<left<<", mid="<<mid<<", right="<<right;
    cout<<" | arr[mid]="<<arr[mid]<<endl;
    
    if(arr[mid] == target){                 // Found
        cout<<"Found at index "<<mid<<endl;
        return mid;
    }
    
    if(arr[mid] < target){                  // Search right half
        cout<<"Target > mid, searching right half"<<endl;
        return binarySearchRecursive(arr, mid + 1, right, target, depth + 1);
    }
    else{                                   // Search left half
        cout<<"Target < mid, searching left half"<<endl;
        return binarySearchRecursive(arr, left, mid - 1, target, depth + 1);
    }
}

void binarySearchRecursiveWrapper(int arr[], int n, int target){
    cout<<"\n--- Binary Search (Recursive) ---"<<endl;
    cout<<"Searching for "<<target<<" in sorted array: ";
    displayArray(arr, n);
    
    int result = binarySearchRecursive(arr, 0, n-1, target);
    
    if(result == -1){
        cout<<"Element not found"<<endl;
    }
}

// ===== JUMP SEARCH =====
// Searches by jumping ahead by fixed steps
// Works on SORTED arrays
// Time Complexity: O(√n)
// Space Complexity: O(1)
// Better than linear search, not as good as binary search
int jumpSearch(int arr[], int n, int target){
    cout<<"\n--- Jump Search ---"<<endl;
    cout<<"Searching for "<<target<<" in sorted array: ";
    displayArray(arr, n);
    
    int step = sqrt(n);                     // Optimal jump size is √n
    int prev = 0;
    
    cout<<"Jump size: "<<step<<endl;
    
    // Jump until we find block where element may exist
    while(arr[min(step, n) - 1] < target){
        cout<<"Jumping from index "<<prev<<" to "<<step;
        cout<<" | arr["<<min(step, n)-1<<"]="<<arr[min(step, n)-1]<<endl;
        
        prev = step;
        step += sqrt(n);
        
        if(prev >= n){                      // Element not present
            cout<<"Jumped beyond array"<<endl;
            return -1;
        }
    }
    
    // Linear search in the block
    cout<<"Found potential block, doing linear search from "<<prev<<endl;
    while(arr[prev] < target){
        cout<<"Checking index "<<prev<<": "<<arr[prev]<<endl;
        prev++;
        
        if(prev == min(step, n)){           // Reached next block
            return -1;
        }
    }
    
    // Check if element found
    if(arr[prev] == target){
        cout<<"Found at index "<<prev<<endl;
        return prev;
    }
    
    return -1;
}

// ===== INTERPOLATION SEARCH =====
// Improvement over binary search for uniformly distributed data
// Time Complexity: O(log log n) for uniform distribution, O(n) worst case
// Space Complexity: O(1)
// Only works on SORTED arrays with uniform distribution
int interpolationSearch(int arr[], int n, int target){
    cout<<"\n--- Interpolation Search ---"<<endl;
    cout<<"Searching for "<<target<<" in sorted array: ";
    displayArray(arr, n);
    
    int left = 0;
    int right = n - 1;
    int iteration = 1;
    
    while(left <= right && target >= arr[left] && target <= arr[right]){
        if(left == right){
            if(arr[left] == target){
                cout<<"Found at index "<<left<<endl;
                return left;
            }
            return -1;
        }
        
        // Probe position calculation (interpolation formula)
        int pos = left + ((target - arr[left]) * (right - left)) / 
                         (arr[right] - arr[left]);
        
        cout<<"Iteration "<<iteration<<": left="<<left<<", pos="<<pos<<", right="<<right;
        cout<<" | arr[pos]="<<arr[pos]<<endl;
        
        if(arr[pos] == target){             // Found
            cout<<"Found at index "<<pos<<endl;
            return pos;
        }
        
        if(arr[pos] < target){              // Search right
            left = pos + 1;
            cout<<"Target > pos, searching right"<<endl;
        }
        else{                               // Search left
            right = pos - 1;
            cout<<"Target < pos, searching left"<<endl;
        }
        
        iteration++;
    }
    
    return -1;
}

int main(){
    cout<<"========== SEARCHING ALGORITHMS =========="<<endl;
    
    // Test Linear Search (works on unsorted array)
    int arr1[] = {64, 34, 25, 12, 22, 11, 90};
    int n1 = sizeof(arr1)/sizeof(arr1[0]);
    int result1 = linearSearch(arr1, n1, 22);
    if(result1 == -1)
        cout<<"Element not found"<<endl;
    else
        cout<<"Element found at index "<<result1<<endl;
    
    // Sorted array for binary, jump, and interpolation search
    int arr2[] = {2, 5, 8, 12, 16, 23, 38, 45, 56, 67, 78};
    int n2 = sizeof(arr2)/sizeof(arr2[0]);
    
    // Test Binary Search (Iterative)
    int result2 = binarySearchIterative(arr2, n2, 23);
    if(result2 == -1)
        cout<<"Element not found"<<endl;
    else
        cout<<"Element found at index "<<result2<<endl;
    
    // Test Binary Search (Recursive)
    binarySearchRecursiveWrapper(arr2, n2, 45);
    
    // Test Jump Search
    int result3 = jumpSearch(arr2, n2, 56);
    if(result3 == -1)
        cout<<"Element not found"<<endl;
    else
        cout<<"Element found at index "<<result3<<endl;
    
    // Test Interpolation Search
    int result4 = interpolationSearch(arr2, n2, 38);
    if(result4 == -1)
        cout<<"Element not found"<<endl;
    else
        cout<<"Element found at index "<<result4<<endl;
    
    return 0;
}

/*
Concepts Learned:
1. Searching finds position of target element in collection
2. Linear Search: Checks each element, works on any array
3. Binary Search: Divides search space in half, requires sorted array
4. Jump Search: Jumps by √n steps, then linear search in block
5. Interpolation Search: Uses value distribution for position estimation
6. Binary search much faster than linear for large sorted arrays
7. Choice depends on: sorted/unsorted, size, distribution

Key Points To Remember:
1. Linear Search: O(n), works on unsorted, simple
2. Binary Search: O(log n), needs sorted array, most common
3. Jump Search: O(√n), compromise between linear and binary
4. Interpolation: O(log log n) uniform, O(n) worst, needs sorted uniform data
5. Binary search: mid = left + (right-left)/2 prevents overflow
6. Jump optimal step size is √n
7. Interpolation good for large sorted uniformly distributed data

Comparison Table:
Algorithm         | Time Complexity | Space | Sorted Required | Notes
------------------|-----------------|-------|-----------------|------------------
Linear Search     | O(n)            | O(1)  | No              | Simple, any array
Binary (Iterative)| O(log n)        | O(1)  | Yes             | Most common
Binary (Recursive)| O(log n)        | O(logn)| Yes            | Uses stack space
Jump Search       | O(√n)           | O(1)  | Yes             | Middle ground
Interpolation     | O(log log n)*   | O(1)  | Yes             | *uniform distribution

When to Use:
- Linear: Small arrays, unsorted data, or finding all occurrences
- Binary: Large sorted arrays (most common choice)
- Jump: When jumping is cheaper than calculating mid
- Interpolation: Large sorted uniformly distributed data

Interview Tips:
- Binary search is most frequently asked
- Practice both iterative and recursive implementations
- Handle edge cases: empty array, single element, target not present
- Know how to find first/last occurrence using binary search
- Understand lower_bound and upper_bound concepts
- Common variations: search in rotated array, peak element
- Remember: mid = left + (right-left)/2 to avoid overflow
*/
