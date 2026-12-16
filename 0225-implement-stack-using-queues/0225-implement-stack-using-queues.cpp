class MyStack {
public:
    queue<int> q;
    MyStack() {
        
    }
    
    void push(int x) {
        q.push(x);
    }
    
    int pop() {
        if(q.empty()) return -1;
        int sizee = q.size()-1;
        while(sizee--){
            q.push(q.front());
            q.pop();
        }  int popped = q.front();q.pop();
        return popped;
    }
    
    int top() {
        if(q.empty()) return -1;
        int sizee = q.size()-1;
        while(sizee--){
            q.push(q.front());
            q.pop();
        }
        int popped = q.front();
        q.push(popped);
        q.pop();
        return popped;
    }
    
    bool empty() {
        return q.empty();
    }
};

/**
 * Your MyStack object will be instantiated and called as such:
 * MyStack* obj = new MyStack();
 * obj->push(x);
 * int param_2 = obj->pop();
 * int param_3 = obj->top();
 * bool param_4 = obj->empty();
 */