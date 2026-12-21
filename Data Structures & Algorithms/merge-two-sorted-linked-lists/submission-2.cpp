#include <print>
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
    static ListNode* pop_front(ListNode*& l1) {
        auto node = l1;
        l1 = l1->next;
        node->next = nullptr;
        
        return node;
    }
    static ListNode* pop_next(ListNode*& l1, ListNode*& l2) {
        if (!l1 && !l2) return nullptr;
        if (l1 == nullptr) return pop_front(l2);
        if (l2 == nullptr) return pop_front(l1);

        auto& smallest = l1->val < l2->val ? l1 : l2;
        
        return pop_front(smallest);
    }
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode* merged_head = pop_next(list1,list2);
        if (!merged_head) return nullptr;
        ListNode* tail = merged_head;
        while (list1 && list2) {
            auto n = pop_next(list1, list2);
            tail->next = n;
            tail = tail->next;
        }

        if (list1) {
            tail->next = list1;
        }
        if (list2) {
            tail->next = list2;
        }
        return merged_head;
    }
};
