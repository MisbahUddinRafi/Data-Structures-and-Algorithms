#include <iostream>
using namespace std;

string reverseString(const string& input) {
    string reversed = input;
    int n = reversed.length();
    for (int i = 0; i < n / 2; ++i) {
        char temp = reversed[i]; 
        reversed[i] = reversed[n-1-i]; 
        reversed[n-1-i] = temp; 
    }
    return reversed;
}



int maxOfThree(int a, int b, int c) {
    if (a >= b && a >= c) return a;
    else if (b >= a && b >= c) return b;
    else return c;
}



void globalALignment (string& s1, string& s2, int match, int mismatch, int gap) {
    int len1 = s1.length();
    int len2 = s2.length();

    int dp[len1+1][len2+1];
    
    // initialize: 
    for (int i = 0; i <= len1; i++) dp[i][0] = i*gap; 
    for (int j = 0; j <= len2; j++) dp[0][j] = j*gap; 


    // calculate the best match score: 
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int score; 
            if (s1[i-1] == s2[j-1]) score = match; 
            else score = mismatch;

            int matchOrMismatch = dp[i-1][j-1] + score; 
            int gapIn1 = dp[i][j-1] + gap;
            int gapIn2 = dp[i-1][j] + gap; 

            dp[i][j] = maxOfThree(matchOrMismatch, gapIn1, gapIn2);
            
        }
    }


    // find the best alignment: 
    string align1 = ""; 
    string align2 = ""; 

    int i = len1; 
    int j = len2; 

    while (i > 0 && j > 0) {
        int score = (s1[i-1] == s2[j-1])? match: mismatch;
        
        if (dp[i][j] == dp[i-1][j-1] + score) {         // match or mismatch
            align1 += s1[i-1]; 
            align2 += s2[j-1]; 
            i--; 
            j--; 
        } else if (dp[i][j] == dp[i][j-1] + gap) {      // gap in seq1
            align1 += "-"; 
            align2 += s2[j-1]; 
            j--;
        } else {
            align1 += s1[i-1]; 
            align2 += "-"; 
            i--; 
        }

    }


    // remaining sequences:
    while (i) {
        align1 += s1[i-1]; 
        align2 += "-"; 
        i--; 
    }

    while (j) {
        align1 += "-"; 
        align2 += s2[j-1]; 
        j--; 
    }


    align1 = reverseString(align1);
    align2 = reverseString(align2); 
    
    
    cout << "Alignment Score: " << dp[len1][len2] << endl;
    cout << "Aligned Sequence 1: " << align1 << endl;
    cout << "Aligned Sequence 2: " << align2 << endl;
    
}





void localAlignment (string& s1, string& s2, int match, int mismatch, int gap) {
    int n = s1.length();
    int m = s2.length();

    int dp[n+1][m+1]; 
    int maxScore = 0;
    int max_i = 0, max_j = 0;

    // initialize: 
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= m; ++j) {
            dp[i][j] = 0; 
        }
    }

    // calculate the best match score:
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            int matchOrMismatch = dp[i - 1][j - 1] + (s1[i - 1] == s2[j - 1] ? match : mismatch);
            int gapIn2 = dp[i - 1][j] + gap;
            int gapIn1 = dp[i][j - 1] + gap;
            
            dp[i][j] = maxOfThree(matchOrMismatch, gapIn1, gapIn2); 
            if (dp[i][j] < 0) dp[i][j] = 0; 

            if (dp[i][j] > maxScore) {
                maxScore = dp[i][j];
                max_i = i;
                max_j = j;
            }
        }
    }


    // find the best local alignmetn
    string align1 = "", align2 = "";
    int i = max_i, j = max_j;

    while (i > 0 && j > 0 && dp[i][j] > 0) {
        if (dp[i][j] == dp[i - 1][j - 1] + (s1[i - 1] == s2[j - 1] ? match : mismatch)) {
            align1 += s1[i - 1];
            align2 += s2[j - 1];
            --i; --j;
        } else if (dp[i][j] == dp[i - 1][j] + gap) {
            align1 += s1[i - 1];
            align2 += '-';
            --i;
        } else {
            align1 += '-';
            align2 += s2[j - 1];
            --j;
        }
    }

    // Reverse final aligned strings
    align1 = reverseString(align1);
    align2 = reverseString(align2);

    // Output
    cout << "Max Alignment Score: " << maxScore << endl;
    cout << "Aligned Subsequence 1: " << align1 << endl;
    cout << "Aligned Subsequence 2: " << align2 << endl;
}


int main() {

    // variables: 
    string seq1; 
    string seq2; 
    int MATCH_SCORE; 
    int MISMATCH_PENALTY; 
    int GAP_PENALTY; 


    // take inputs: 
    cout << "Enter first sequence: "; 
    cin >> seq1; 
    cout << "Enter second sequence: "; 
    cin >> seq2; 

    cout << "Enter match score: "; 
    cin >> MATCH_SCORE;
    cout << "Enter mismatch penalty: "; 
    cin >> MISMATCH_PENALTY; 
    cout << "Enter gap penalty: "; 
    cin >> GAP_PENALTY; 



    

    globalALignment(seq1, seq2, MATCH_SCORE, MISMATCH_PENALTY, GAP_PENALTY);
    cout << endl; 
    localAlignment(seq1, seq2, MATCH_SCORE, MISMATCH_PENALTY, GAP_PENALTY);

    return 0; 
}