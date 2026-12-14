class Solution {
public:
    bool isAnagram(string s, string t) {
       if(s.length()!=t.length()) return false;
       int arr[256];
       for(int i=0;i<s.length();++i){
        arr[s[i]-'a']++;
        arr[t[i]-'a']--;
       }
       for(int i=0;i<256;++i){
        if(arr[i]!=0) return false;
       }
       return true;
    }
};