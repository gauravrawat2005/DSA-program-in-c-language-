#include <stdio.h>
#include <math.h>

// Function prototype
int jumpSearch(int arr[], int n, int target);

int main() {
    int arr[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target = 10;
    
    printf("Sorted Array: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nSearching for: %d\n", target);
    
    int result = jumpSearch(arr, n, target);
    
    if(result != -1) {
        printf("Element %d found at index %d\n", target, result);
    } else {
        printf("Element %d not found in the array\n", target);
    }
    
    return 0;
}

int jumpSearch(int arr[], int n, int target) {
    int step = sqrt(n);
    int prev = 0;
    
    // Finding the block where element may be present
    while(arr[step - 1] < target && step < n) {
        prev = step;
        step += sqrt(n);
        if(step > n - 1) {
            step = n;
        }
    }
    
    // Linear search in the identified block
    for(int i = prev; i < step && i < n; i++) {
        if(arr[i] == target) {
            return i;
        }
    }
    
    return -1;
}