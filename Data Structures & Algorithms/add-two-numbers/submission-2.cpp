/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

class Solution {
public:
    static pair<int,ListNode*> add_digits(ListNode* d1, ListNode* d2, const int carry = 0) {
        auto v1 = d1 ? d1->val : 0;
        auto v2 = d2 ? d2->val : 0;
        auto sum = v2 + v1 + carry;
        auto new_carry{0};
        
        if (sum >= 10) {
            new_carry = 1;     
            sum = sum % 10;
        }

        return {new_carry, new ListNode(sum)};
    }
    
    static ListNode* next_node(ListNode* head) {
        if (!head) return nullptr;
        return head->next;
    }
    static void push_back(ListNode*& tail, ListNode* node) {
        if (!tail) return;
        tail->next = node;

        tail = node;
    }
    
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        auto c1 = l1;
        auto c2 = l2;
        auto [carry, head] = add_digits(c1,c2);
        auto tail = head;
        
        c1 = next_node(c1);
        c2 = next_node(c2);
        
        
        while (c1 || c2 || carry != 0) {
            auto res = add_digits(c1,c2, carry);
            carry = res.first;
            auto sum = res.second;

            // add to res
            push_back(tail, sum);

            c1 = next_node(c1);
            c2 = next_node(c2);
        }
        return head;
    }
};
