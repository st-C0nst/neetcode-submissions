#include <stack>

class MinStack {
public:
    MinStack() {
        
    }
    
    void push(int val) {
        auto new_min = m_stack.empty() ? val : std::min(val, getMin());
        m_stack.push({val, new_min});
    }
    
    void pop() {
        m_stack.pop();
    }
    
    int top() {
        return m_stack.top().first;
    }
    
    int getMin() {
        return m_stack.top().second;
        
    }
    private:
    stack<pair<int,int>> m_stack;
};
