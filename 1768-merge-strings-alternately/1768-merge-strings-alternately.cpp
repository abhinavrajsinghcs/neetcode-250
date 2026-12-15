class Solution {
public:
    string mergeAlternately(string word1, string word2) {
        string ans = "";
        int ch1 = 0;
        while(ch1 < word1.length() && ch1 < word2.length()){
            ans.push_back(word1[ch1]);
            ans.push_back(word2[ch1]);
            ch1++;
        }
        while(ch1 < word1.length()){
            ans.push_back(word1[ch1++]);
        }
        while(ch1 < word2.length()){
            ans.push_back(word2[ch1++]);
        }
        return ans;
    }
};