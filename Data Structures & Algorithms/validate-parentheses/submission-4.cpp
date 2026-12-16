#include <stack>
using namespace std;

unordered_map<char, char> closing_map {
    {'{','}'},
    {'[',']'},
    {'(',')'},
};
class Solution {
public:
    static bool is_opening(unsigned char c) {
        return c == '{' || c == '(' || c == '[';
    }
    
    bool isValid(string s) {
        std::stack<char> parens;
        
        for (const auto c : s) {
            if (!is_opening(c) && parens.empty()) {
                return false;
            }
            
            if (!is_opening(c) && closing_map[parens.top()] != c) {
                return false;
            }
            if (is_opening(c)) {
                parens.push(c);
            }
            else {
                parens.pop();
            }
        }
        
        return parens.empty();
    }
};
