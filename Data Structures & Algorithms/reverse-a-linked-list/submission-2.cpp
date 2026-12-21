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
    ListNode* reverseList(ListNode* head) {
        auto reverse_list = [](this auto&& self, ListNode* head) -> pair<ListNode*,ListNode*> {
            if (head == nullptr) return {nullptr,nullptr};
            auto next = head->next;
            head->next = nullptr;
            auto [rev_head, rev_tail] = self(next);
            if (rev_head == nullptr) return {head, head};
            
            rev_tail->next = head;
            return {rev_head, head};
        };
        return reverse_list(head).first;
    }
};
