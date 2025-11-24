#include<iostream>
using namespace std;

// Display array elements
void displayArray(int arr[], int n){
    for(int i = 0; i < n; i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl;
}

// ===== BUBBLE SORT =====
// Compares adjacent elements and swaps if in wrong order
// Time Complexity: O(n²) worst and average, O(n) best (optimized version)
// Space Complexity: O(1)
// Stable: Yes (maintains relative order of equal elements)
void bubbleSort(int arr[], int n){
    cout<<"\n--- Bubble Sort ---"<<endl;
    cout<<"Initial array: ";
    displayArray(arr, n);
    
    for(int i = 0; i < n-1; i++){           // n-1 passes
        bool swapped = false;                // For optimization
        
        for(int j = 0; j < n-i-1; j++){     // Each pass pushes largest to end
            if(arr[j] > arr[j+1]){          // Compare adjacent elements
                // Swap if in wrong order
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
                swapped = true;
            }
        }
        
        cout<<"After pass "<<i+1<<": ";
        displayArray(arr, n);
        
        // If no swaps in a pass, array is sorted
        if(!swapped){
            cout<<"Array sorted early at pass "<<i+1<<endl;
            break;
        }
    }
    
    cout<<"Final sorted array: ";
    displayArray(arr, n);
}

// ===== SELECTION SORT =====
// Finds minimum element and places it at beginning
// Time Complexity: O(n²) in all cases
// Space Complexity: O(1)
// Stable: No (can swap non-adjacent elements)
void selectionSort(int arr[], int n){
    cout<<"\n--- Selection Sort ---"<<endl;
    cout<<"Initial array: ";
    displayArray(arr, n);
    
    for(int i = 0; i < n-1; i++){           // n-1 passes
        int minIndex = i;                    // Assume first unsorted element is minimum
        
        // Find minimum in unsorted part
        for(int j = i+1; j < n; j++){
            if(arr[j] < arr[minIndex]){
                minIndex = j;                // Update minimum index
            }
        }
        
        // Swap minimum with first unsorted element
        if(minIndex != i){
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
        
        cout<<"After pass "<<i+1<<": ";
        displayArray(arr, n);
    }
    
    cout<<"Final sorted array: ";
    displayArray(arr, n);
}

// ===== INSERTION SORT =====
// Builds sorted array one element at a time
// Time Complexity: O(n²) worst, O(n) best
// Space Complexity: O(1)
// Stable: Yes
void insertionSort(int arr[], int n){
    cout<<"\n--- Insertion Sort ---"<<endl;
    cout<<"Initial array: ";
    displayArray(arr, n);
    
    for(int i = 1; i < n; i++){             // Start from second element
        int key = arr[i];                    // Element to be inserted
        int j = i - 1;
        
        // Shift elements greater than key to right
        while(j >= 0 && arr[j] > key){
            arr[j+1] = arr[j];               // Shift right
            j--;
        }
        
        arr[j+1] = key;                      // Insert key at correct position
        
        cout<<"After inserting "<<key<<": ";
        displayArray(arr, n);
    }
    
    cout<<"Final sorted array: ";
    displayArray(arr, n);
}

// ===== MERGE SORT =====
// Divide and conquer algorithm
// Time Complexity: O(n log n) in all cases
// Space Complexity: O(n)
// Stable: Yes

// Merge two sorted subarrays
void merge(int arr[], int left, int mid, int right){
    int n1 = mid - left + 1;                // Size of left subarray
    int n2 = right - mid;                   // Size of right subarray
    
    // Create temporary arrays
    int* leftArr = new int[n1];
    int* rightArr = new int[n2];
    
    // Copy data to temporary arrays
    for(int i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for(int i = 0; i < n2; i++)
        rightArr[i] = arr[mid + 1 + i];
    
    // Merge the temporary arrays back
    int i = 0, j = 0, k = left;
    
    while(i < n1 && j < n2){
        if(leftArr[i] <= rightArr[j]){      // Take from left if smaller/equal
            arr[k] = leftArr[i];
            i++;
        }
        else{                                // Take from right if smaller
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }
    
    // Copy remaining elements of leftArr
    while(i < n1){
        arr[k] = leftArr[i];
        i++;
        k++;
    }
    
    // Copy remaining elements of rightArr
    while(j < n2){
        arr[k] = rightArr[j];
        j++;
        k++;
    }
    
    // Free temporary arrays
    delete[] leftArr;
    delete[] rightArr;
}

// Merge sort main function
void mergeSort(int arr[], int left, int right){
    if(left < right){
        int mid = left + (right - left) / 2; // Find middle point
        
        mergeSort(arr, left, mid);           // Sort first half
        mergeSort(arr, mid + 1, right);      // Sort second half
        merge(arr, left, mid, right);        // Merge sorted halves
    }
}

void mergeSortWrapper(int arr[], int n){
    cout<<"\n--- Merge Sort ---"<<endl;
    cout<<"Initial array: ";
    displayArray(arr, n);
    
    mergeSort(arr, 0, n-1);
    
    cout<<"Final sorted array: ";
    displayArray(arr, n);
}

// ===== QUICK SORT =====
// Divide and conquer using pivot
// Time Complexity: O(n log n) average, O(n²) worst
// Space Complexity: O(log n) for recursion stack
// Stable: No

// Partition function - places pivot at correct position
int partition(int arr[], int low, int high){
    int pivot = arr[high];                  // Choose last element as pivot
    int i = low - 1;                        // Index of smaller element
    
    for(int j = low; j < high; j++){
        if(arr[j] < pivot){                 // If element smaller than pivot
            i++;
            // Swap arr[i] and arr[j]
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    // Place pivot at correct position
    int temp = arr[i+1];
    arr[i+1] = arr[high];
    arr[high] = temp;
    
    return i + 1;                           // Return pivot index
}

// Quick sort main function
void quickSort(int arr[], int low, int high){
    if(low < high){
        int pi = partition(arr, low, high); // Partition index
        
        quickSort(arr, low, pi - 1);        // Sort left of pivot
        quickSort(arr, pi + 1, high);       // Sort right of pivot
    }
}

void quickSortWrapper(int arr[], int n){
    cout<<"\n--- Quick Sort ---"<<endl;
    cout<<"Initial array: ";
    displayArray(arr, n);
    
    quickSort(arr, 0, n-1);
    
    cout<<"Final sorted array: ";
    displayArray(arr, n);
}

int main(){
    cout<<"========== SORTING ALGORITHMS =========="<<endl;
    
    // Test Bubble Sort
    int arr1[] = {64, 34, 25, 12, 22, 11, 90};
    int n1 = sizeof(arr1)/sizeof(arr1[0]);
    bubbleSort(arr1, n1);
    
    // Test Selection Sort
    int arr2[] = {64, 25, 12, 22, 11};
    int n2 = sizeof(arr2)/sizeof(arr2[0]);
    selectionSort(arr2, n2);
    
    // Test Insertion Sort
    int arr3[] = {12, 11, 13, 5, 6};
    int n3 = sizeof(arr3)/sizeof(arr3[0]);
    insertionSort(arr3, n3);
    
    // Test Merge Sort
    int arr4[] = {38, 27, 43, 3, 9, 82, 10};
    int n4 = sizeof(arr4)/sizeof(arr4[0]);
    mergeSortWrapper(arr4, n4);
    
    // Test Quick Sort
    int arr5[] = {10, 7, 8, 9, 1, 5};
    int n5 = sizeof(arr5)/sizeof(arr5[0]);
    quickSortWrapper(arr5, n5);
    
    return 0;
}

/*
Concepts Learned:
1. Sorting arranges elements in specific order (ascending/descending)
2. Bubble Sort: Repeatedly swaps adjacent elements if wrong order
3. Selection Sort: Finds minimum and places at beginning
4. Insertion Sort: Builds sorted array one element at a time
5. Merge Sort: Divide and conquer, merges sorted subarrays
6. Quick Sort: Uses pivot to partition array
7. Stable sort maintains relative order of equal elements
8. In-place sorting uses O(1) extra space

Key Points To Remember:
1. Bubble Sort: O(n²), simple but slow, stable, in-place
2. Selection Sort: O(n²) always, not stable, in-place
3. Insertion Sort: O(n²) worst, O(n) best, stable, in-place, good for small/nearly sorted
4. Merge Sort: O(n log n) always, stable, NOT in-place (needs O(n) space)
5. Quick Sort: O(n log n) average, O(n²) worst, not stable, in-place
6. Best general-purpose: Merge Sort (guaranteed O(n log n))
7. Best for small arrays: Insertion Sort
8. Most used in practice: Quick Sort (average case very fast)

Comparison Table:
Algorithm      | Best    | Average  | Worst   | Space | Stable
---------------|---------|----------|---------|-------|-------
Bubble Sort    | O(n)    | O(n²)    | O(n²)   | O(1)  | Yes
Selection Sort | O(n²)   | O(n²)    | O(n²)   | O(1)  | No
Insertion Sort | O(n)    | O(n²)    | O(n²)   | O(1)  | Yes
Merge Sort     | O(nlogn)| O(nlogn) | O(nlogn)| O(n)  | Yes
Quick Sort     | O(nlogn)| O(nlogn) | O(n²)   | O(logn)| No

Interview Tips:
- Know time/space complexity of each algorithm
- Understand when to use which algorithm
- Merge Sort: External sorting, guaranteed O(n log n)
- Quick Sort: In-place, cache-friendly, fastest average case
- Insertion Sort: Best for small or nearly sorted arrays
- Practice implementation without looking at code
- Know optimization techniques (3-way partition for Quick Sort)
*/
