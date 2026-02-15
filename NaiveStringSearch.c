#include <stdio.h>
#include <string.h>

// Function prototype
int naiveStringSearch(char text[], char pattern[]);

int main() {
    char text[] = "AABAACAADAABAAABAA";
    char pattern[] = "AABA";
    
    printf("Text: %s\n", text);
    printf("Pattern: %s\n", pattern);
    
    int result = naiveStringSearch(text, pattern);
    
    if(result != -1) {
        printf("Pattern found at index %d\n", result);
    } else {
        printf("Pattern not found in the text\n");
    }
    
    // Test with another pattern
    char pattern2[] = "XYZ";
    printf("\nText: %s\n", text);
    printf("Pattern: %s\n", pattern2);
    
    result = naiveStringSearch(text, pattern2);
    
    if(result != -1) {
        printf("Pattern found at index %d\n", result);
    } else {
        printf("Pattern not found in the text\n");
    }
    
    return 0;
}

int naiveStringSearch(char text[], char pattern[]) {
    int n = strlen(text);
    int m = strlen(pattern);
    
    for(int i = 0; i <= n - m; i++) {
        int j;
        for(j = 0; j < m; j++) {
            if(text[i + j] != pattern[j]) {
                break;
            }
        }
        
        if(j == m) {
            return i;  // Pattern found at index i
        }
    }
    
    return -1;  // Pattern not found
}