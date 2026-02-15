#include <stdio.h>

// Function prototype
int interpolationSearch(int arr[], int n, int target);

int main() {
    int arr[] = {10, 12, 13, 16, 18, 19, 20, 21, 22, 23, 24, 33, 35, 42, 47};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target = 18;
    
    printf("Sorted Array: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nSearching for: %d\n", target);
    
    int result = interpolationSearch(arr, n, target);
    
    if(result != -1) {
        printf("Element %d found at index %d\n", target, result);
    } else {
        printf("Element %d not found in the array\n", target);
    }
    
    return 0;
}

int interpolationSearch(int arr[], int n, int target) {
    int low = 0;
    int high = n - 1;
    
    while(low <= high && target >= arr[low] && target <= arr[high]) {
        if(low == high) {
            if(arr[low] == target) {
                return low;
            }
            return -1;
        }
        
        // Probing the position with formula
        int pos = low + (((double)(high - low) / (arr[high] - arr[low])) * (target - arr[low]));
        
        if(arr[pos] == target) {
            return pos;
        }
        
        if(arr[pos] < target) {
            low = pos + 1;
        } else {
            high = pos - 1;
        }
    }
    
    return -1;
}