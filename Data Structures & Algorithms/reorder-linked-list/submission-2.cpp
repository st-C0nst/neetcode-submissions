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
    static ListNode* pop_front(ListNode*& head) {
        if (!head) return nullptr;
        auto node = head;
        head = head->next;
        node->next = nullptr;
        return node;
    }
    static ListNode* push_back(ListNode*& tail, ListNode*& node) {
        if (!tail || !node) return tail;
        tail->next = node;
        tail = node;
        return tail;
    }
    
    static pair<ListNode*, ListNode*> split_list(ListNode*& head) {
        if (!head) return {head, nullptr};
        auto fast = head->next;
        auto slow = head;
        while (fast && fast->next) {
            fast = fast->next->next;
            slow = slow->next;
        }
        auto l2 = slow->next;
        slow->next = nullptr;
        return {head, l2};
    }

    static ListNode* reverse_list(ListNode* head) {
        if (!head) return nullptr;
        ListNode* curr = head;
        ListNode* prev{}, *next{};

        while (curr) {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        return prev;
    }
    static void print_list(ListNode* head) {
        std::print("[");
        while (head) {
            std::print("{}, ", head->val);
            head=head->next;
        }
        std::println("]");
    }
    static ListNode* merge_lists(ListNode* l1, ListNode* l2) {
        auto head = pop_front(l1);
        auto tail = head;
        
        while (l2 && l1) {
            auto a = pop_front(l2);
            auto b = pop_front(l1);
            push_back(tail, a);
            push_back(tail, b);
        }
        if (l2) push_back(tail, l2);
        if (l1) push_back(tail, l1);
        return head;
    }
    void reorderList(ListNode* head) {
        auto [a,b] = split_list(head);
        auto reverse = reverse_list(b);
        auto merged_list = merge_lists(a,reverse);
    }
};
