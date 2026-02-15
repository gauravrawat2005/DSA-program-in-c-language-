#include <stdio.h>
#include <string.h>

#define d 256  // Number of characters in the alphabet

// Function prototype
int rabinKarpSearch(char text[], char pattern[], int q);

int main() {
    char text[] = "GEEKS FOR GEEKS";
    char pattern[] = "GEEK";
    int prime = 101;  // A prime number
    
    printf("Text: %s\n", text);
    printf("Pattern: %s\n", pattern);
    
    int result = rabinKarpSearch(text, pattern, prime);
    
    if(result != -1) {
        printf("Pattern found at index %d\n", result);
    } else {
        printf("Pattern not found in the text\n");
    }
    
    // Test with another pattern
    char pattern2[] = "FOR";
    printf("\nText: %s\n", text);
    printf("Pattern: %s\n", pattern2);
    
    result = rabinKarpSearch(text, pattern2, prime);
    
    if(result != -1) {
        printf("Pattern found at index %d\n", result);
    } else {
        printf("Pattern not found in the text\n");
    }
    
    return 0;
}

int rabinKarpSearch(char text[], char pattern[], int q) {
    int n = strlen(text);
    int m = strlen(pattern);
    
    if(m == 0) return 0;
    if(n < m) return -1;
    
    int p = 0;  // Hash value for pattern
    int t = 0;  // Hash value for text
    int h = 1;
    
    // Calculate h = d^(m-1) % q
    for(int i = 0; i < m - 1; i++) {
        h = (h * d) % q;
    }
    
    // Calculate initial hash values for pattern and first window of text
    for(int i = 0; i < m; i++) {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }
    
    // Slide the pattern over text
    for(int i = 0; i <= n - m; i++) {
        // Check if hash values match
        if(p == t) {
            int j;
            for(j = 0; j < m; j++) {
                if(text[i + j] != pattern[j]) {
                    break;
                }
            }
            
            if(j == m) {
                return i;  // Pattern found
            }
        }
        
        // Calculate hash value for next window
        if(i < n - m) {
            t = (d * (t - text[i] * h) + text[i + m]) % q;
            
            // Make sure t is positive
            if(t < 0) {
                t += q;
            }
        }
    }
    
    return -1;  // Pattern not found
}