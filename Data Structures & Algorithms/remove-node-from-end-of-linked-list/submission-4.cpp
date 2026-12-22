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
    static ListNode* remove_node(ListNode* prev) {
        if (!prev || !prev->next) return nullptr;
        auto node = prev->next;
        prev->next = prev->next->next;
        node->next = nullptr;
        return node;
    }
    
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode* prev(head),*tail(head);
        
        for (int i = 0; i < n; ++i) {
            if (!tail) return head;
            tail = tail->next;
        }
        // length is n, remove the head
        if (!tail) {
            auto node = head;
            head = head->next;
            return head;
        }
        
        tail = tail->next;

        while (tail) {
            tail = tail->next;
            prev = prev->next;
        }
        
        auto node = remove_node(prev);
        return head;
    }
};
