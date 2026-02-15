#include <stdio.h>

// Function prototype
int ternarySearch(int arr[], int left, int right, int target);

int main() {
    int arr[] = {1, 4, 7, 10, 13, 16, 19, 22, 25, 28, 31, 34};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target = 19;
    
    printf("Sorted Array: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nSearching for: %d\n", target);
    
    int result = ternarySearch(arr, 0, n - 1, target);
    
    if(result != -1) {
        printf("Element %d found at index %d\n", target, result);
    } else {
        printf("Element %d not found in the array\n", target);
    }
    
    return 0;
}

int ternarySearch(int arr[], int left, int right, int target) {
    if(right >= left) {
        int mid1 = left + (right - left) / 3;
        int mid2 = right - (right - left) / 3;
        
        if(arr[mid1] == target) {
            return mid1;
        }
        
        if(arr[mid2] == target) {
            return mid2;
        }
        
        if(target < arr[mid1]) {
            return ternarySearch(arr, left, mid1 - 1, target);
        } else if(target > arr[mid2]) {
            return ternarySearch(arr, mid2 + 1, right, target);
        } else {
            return ternarySearch(arr, mid1 + 1, mid2 - 1, target);
        }
    }
    
    return -1;
}