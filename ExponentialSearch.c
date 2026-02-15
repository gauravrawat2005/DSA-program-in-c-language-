#include <stdio.h>

// Function prototypes
int exponentialSearch(int arr[], int n, int target);
int binarySearch(int arr[], int left, int right, int target);

int main() {
    int arr[] = {2, 3, 4, 10, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target = 45;
    
    printf("Sorted Array: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nSearching for: %d\n", target);
    
    int result = exponentialSearch(arr, n, target);
    
    if(result != -1) {
        printf("Element %d found at index %d\n", target, result);
    } else {
        printf("Element %d not found in the array\n", target);
    }
    
    return 0;
}

int exponentialSearch(int arr[], int n, int target) {
    if(arr[0] == target) {
        return 0;
    }
    
    int i = 1;
    while(i < n && arr[i] <= target) {
        i = i * 2;
    }
    
    return binarySearch(arr, i/2, (i < n) ? i : n - 1, target);
}

int binarySearch(int arr[], int left, int right, int target) {
    while(left <= right) {
        int mid = left + (right - left) / 2;
        
        if(arr[mid] == target) {
            return mid;
        }
        
        if(arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return -1;
}