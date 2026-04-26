#include "the3.h"

// do not add extra libraries, but you can define helper functions below.




/* 
PART 1
you are expected to call recursive_alignment (as the name suggests) recursively to find an alignment. 
initial call_count value given to you will be 0.
you should check if call_count >= 1000000, if so, set possible_alignment string to "STACK LIMIT REACHED", return INT_MIN (or anything - it will not be checked).
*/

int cont(char a,std::string &b,int ind, int j){
    int oy;
    for (int i=ind,oy=0;i<j,oy<3;i++,oy++){
        if (b[i]==a)return i;
        
    }
    return 0;
}

void f(std::string a,std::string b,int al, int j,std::string &result){
    int bu;
    int c=0;
    for (int i=0;i<al;i++){
        if (a[i]==b[i+c]){
            result+=a[i];
            
        } 
        else{
        bu=cont(a[i],b,i,j);
        
         if (bu!=0){
            for (int in=i;in<bu;in++){
                
                result+="_";
                c++;
            }
            result+=a[i];
            
        }
        else{
            if (i==j-1) result+="!";
            else result+=".";
        }
        }
    }
}


int recursive_alignment_helper(const std::string& sequence_A, const std::string& sequence_B, int i, int j, int gap, int mismatch, int match, std::string& possible_alignment, int &call_count) {
    call_count++;
    if (call_count>1000000){
        
        return INT_MIN;
    }

    if (i == 0 && j == 0) {
        return 0;
    } else if (i == 0) {
        return -j * gap;
    } else if (j == 0) {
        return -i * gap;
    }
    int score_match = recursive_alignment_helper(sequence_A, sequence_B, i - 1, j - 1, gap, mismatch, match, possible_alignment, call_count) + (sequence_A[i] == sequence_B[j] ? match : -mismatch);
    int score_gap_A = recursive_alignment_helper(sequence_A, sequence_B, i - 1, j, gap, mismatch, match, possible_alignment, call_count) - gap;
    int score_gap_B = recursive_alignment_helper(sequence_A, sequence_B, i, j - 1, gap, mismatch, match, possible_alignment, call_count) - gap;
    
    int max_score = std::max({score_match, score_gap_A, score_gap_B});
    
    
    
    return max_score;
    
}

int recursive_alignment(std::string sequence_A, std::string sequence_B, int gap, int mismatch, int match, std::string &possible_alignment, int call_count){
    int highest_alignment_score;
    //call_count=0;
    highest_alignment_score=recursive_alignment_helper(sequence_A, sequence_B, sequence_A.length(), sequence_B.length(), gap, mismatch, match, possible_alignment, call_count);
    if (call_count>1000000){
        possible_alignment="STACK LIMIT REACHED";
        return INT_MIN;
    }
    f(sequence_A,sequence_B,sequence_A.length(),sequence_B.length(),possible_alignment);
    //std::reverse(possible_alignment.begin(), possible_alignment.end());
    

    return highest_alignment_score;    
}

/* 
PART 2
you are expected to create a dynamic programming table to find the highest alignment score. 
then you will need to reconstruct a possible alignment string from the table.
*/

int dp_table_alignment1(std::string sequence_A, std::string sequence_B, int gap, int mismatch, int match, std::string &possible_alignment){
    int highest_alignment_score;
    int m = sequence_A.length();
    int n = sequence_B.length();
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));

    for (int i = 1; i <= m; ++i) {
        dp[i][0] = dp[i - 1][0] - gap;
    }

    for (int j = 1; j <= n; ++j) {
        dp[0][j] = dp[0][j - 1] - gap;
    }

    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            int score_match = dp[i - 1][j - 1] + (sequence_A[i - 1] == sequence_B[j - 1] ? match : -mismatch);
            int score_gap_A = dp[i - 1][j] - gap;
            int score_gap_B = dp[i][j - 1] - gap;

            dp[i][j] = std::max({score_match, score_gap_A, score_gap_B});
        }
    }

    int i = m;
    int j = n;
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && dp[i][j] == dp[i - 1][j - 1] + (sequence_A[i - 1] == sequence_B[j - 1] ? match : -mismatch)) {
            possible_alignment += (sequence_A[i - 1] == sequence_B[j - 1] ? sequence_A[i - 1] : '!');
            --i;
            --j;
        } else if (i > 0 && dp[i][j] == dp[i - 1][j] - gap) {
            possible_alignment += '.';
            --i;
        } else if (j > 0 && dp[i][j] == dp[i][j - 1] - gap) {
            possible_alignment += '_';
            --j;
        }
    }

    std::reverse(possible_alignment.begin(), possible_alignment.end());

    highest_alignment_score=dp[m][n];
    
    
    
    return highest_alignment_score;    
}



int dp_table_alignment(std::string sequence_A, std::string sequence_B, int gap, int mismatch, int match, std::string &possible_alignment){
    int highest_alignment_score;
    int m = sequence_A.length();
    int n = sequence_B.length();
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));

    for (int i = 1; i <= m; ++i) {
        dp[i][0] = dp[i - 1][0] - gap;
    }

    for (int j = 1; j <= n; ++j) {
        dp[0][j] = dp[0][j - 1] - gap;
    }

    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            int score_match = dp[i - 1][j - 1] + (sequence_A[i - 1] == sequence_B[j - 1] ? match : -mismatch);
            int score_gap_A = dp[i - 1][j] - gap;
            int score_gap_B = dp[i][j - 1] - gap;

            dp[i][j] = std::max({score_match, score_gap_A, score_gap_B});
        }
    }

    int i = m;
    int j = n;
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && dp[i][j] == dp[i - 1][j - 1] + (sequence_A[i - 1] == sequence_B[j - 1] ? match : -mismatch)) {
            possible_alignment += (sequence_A[i - 1] == sequence_B[j - 1] ? sequence_A[i - 1] : '!');
            --i;
            --j;
        } else if (i > 0 && dp[i][j] == dp[i - 1][j] - gap) {
            possible_alignment += '.';
            --i;
        } else if (j > 0 && dp[i][j] == dp[i][j - 1] - gap) {
            possible_alignment += '_';
            --j;
        }
    }

    std::reverse(possible_alignment.begin(), possible_alignment.end());

    highest_alignment_score=dp[m][n];
    if (sequence_A.length()==sequence_B.length()){
        std::string posa="";
        int high2=dp_table_alignment1(sequence_B,sequence_A,gap,mismatch,match,posa);
        if (posa.length()<possible_alignment.length()) possible_alignment=posa;
        
        return std::max({high2,highest_alignment_score});
    }
    
    
    return highest_alignment_score;    
}
