#include <utility>
#include <print>

class Solution {
public:
    using u8 = std::uint8_t;
    static bool is_op(std::string_view str) {
        return (str.size() == 1 && !is_digit(str[0]));
    }
    static bool is_digit(unsigned char c) {
        return (c >= '0' && c <= '9');
    }

    static int get_num(std::string_view str) {
        int res;
        std::from_chars(str.data(), str.data()+str.size(), res);
        return res;
    }

    static int process_op(unsigned char op, int a, int b) {
        switch (op) {
            case '+':
                return a + b;
                break;
            case '-':
                return a - b;
                break;
            case '/':
                return a / b;
                break;
            case '*':
                return a * b;
                break;
            default:
            return -500;
                // std::unreachable();
        }
    }
    int evalRPN(vector<string>& tokens) {
        stack<int> digits;
        for (const auto& str : tokens) {
            if (!is_op(str)) {
                digits.push(get_num(str));
                continue;
            }
            
            auto a = digits.top();
            digits.pop();
            
            auto b = digits.top();
            digits.pop();

            auto res = process_op(str[0], b,a);
            digits.push(res);
        }
        return digits.top();
    }
};
