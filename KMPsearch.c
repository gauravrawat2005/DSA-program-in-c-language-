#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function prototypes
void computeLPSArray(char pattern[], int m, int lps[]);
int KMPSearch(char text[], char pattern[]);

int main() {
    char text[] = "ABABDABACDABABCABAB";
    char pattern[] = "ABABCABAB";
    
    printf("Text: %s\n", text);
    printf("Pattern: %s\n", pattern);
    
    int result = KMPSearch(text, pattern);
    
    if(result != -1) {
        printf("Pattern found at index %d\n", result);
    } else {
        printf("Pattern not found in the text\n");
    }
    
    // Test with another pattern
    char pattern2[] = "ABA";
    printf("\nText: %s\n", text);
    printf("Pattern: %s\n", pattern2);
    
    result = KMPSearch(text, pattern2);
    
    if(result != -1) {
        printf("Pattern found at index %d\n", result);
    } else {
        printf("Pattern not found in the text\n");
    }
    
    return 0;
}

void computeLPSArray(char pattern[], int m, int lps[]) {
    int len = 0;
    lps[0] = 0;
    int i = 1;
    
    while(i < m) {
        if(pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if(len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

int KMPSearch(char text[], char pattern[]) {
    int n = strlen(text);
    int m = strlen(pattern);
    
    if(m == 0) return 0;
    if(n < m) return -1;
    
    int* lps = (int*)malloc(sizeof(int) * m);
    computeLPSArray(pattern, m, lps);
    
    int i = 0;  // Index for text
    int j = 0;  // Index for pattern
    
    while(i < n) {
        if(pattern[j] == text[i]) {
            i++;
            j++;
        }
        
        if(j == m) {
            free(lps);
            return i - j;  // Pattern found
        } else if(i < n && pattern[j] != text[i]) {
            if(j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
    
    free(lps);
    return -1;  // Pattern not found
}