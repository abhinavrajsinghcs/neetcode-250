class Solution {
public:
    int calPoints(vector<string>& operations) {
        stack<int> st;
        for(auto elem : operations){
            if(elem == "C") st.pop();
            else if(elem == "D") st.push(st.top()*2);
            else if(elem == "+"){
                int a = st.top();st.pop();
                int b = st.top();st.pop();
                st.push(b);
                st.push(a);
                st.push(a+b);
            }
            else st.push(stoi(elem));
        }
        int ans = 0;
        while(!st.empty()){
            ans+=st.top();
            st.pop();
        }
        return ans;
    }
};