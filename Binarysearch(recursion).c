#include <stdio.h>

// Function prototype
int binarySearchRecursive(int arr[], int left, int right, int target);

int main() {
    int arr[] = {3, 6, 9, 12, 15, 18, 21, 24, 27, 30};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target = 18;
    
    printf("Sorted Array: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nSearching for: %d\n", target);
    
    int result = binarySearchRecursive(arr, 0, n - 1, target);
    
    if(result != -1) {
        printf("Element %d found at index %d\n", target, result);
    } else {
        printf("Element %d not found in the array\n", target);
    }
    
    return 0;
}

int binarySearchRecursive(int arr[], int left, int right, int target) {
    if(left <= right) {
        int mid = left + (right - left) / 2;
        
        if(arr[mid] == target) {
            return mid;
        }
        
        if(arr[mid] < target) {
            return binarySearchRecursive(arr, mid + 1, right, target);
        }
        
        return binarySearchRecursive(arr, left, mid - 1, target);
    }
    
    return -1;
}