#include <stdio.h>

// Function prototype
int fibonacciSearch(int arr[], int n, int target);

int main() {
    int arr[] = {10, 22, 35, 40, 45, 50, 80, 82, 85, 90, 100};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target = 85;
    
    printf("Sorted Array: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nSearching for: %d\n", target);
    
    int result = fibonacciSearch(arr, n, target);
    
    if(result != -1) {
        printf("Element %d found at index %d\n", target, result);
    } else {
        printf("Element %d not found in the array\n", target);
    }
    
    return 0;
}

int fibonacciSearch(int arr[], int n, int target) {
    int fib2 = 0;  // (m-2)th Fibonacci number
    int fib1 = 1;  // (m-1)th Fibonacci number
    int fibM = fib2 + fib1;  // mth Fibonacci number
    
    while(fibM < n) {
        fib2 = fib1;
        fib1 = fibM;
        fibM = fib2 + fib1;
    }
    
    int offset = -1;
    
    while(fibM > 1) {
        int i = (offset + fib2) < (n - 1) ? (offset + fib2) : (n - 1);
        
        if(arr[i] < target) {
            fibM = fib1;
            fib1 = fib2;
            fib2 = fibM - fib1;
            offset = i;
        } else if(arr[i] > target) {
            fibM = fib2;
            fib1 = fib1 - fib2;
            fib2 = fibM - fib1;
        } else {
            return i;
        }
    }
    
    if(fib1 && offset + 1 < n && arr[offset + 1] == target) {
        return offset + 1;
    }
    
    return -1;
}