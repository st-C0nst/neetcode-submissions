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

#include <ranges>

namespace rg = std::ranges;
namespace vs = std::views;

class Solution {
public:
    struct Compare {
      bool operator()(const ListNode* a, const ListNode* b) {
        return a->val > b->val;
      }
    };
    
    using MinHeap = std::priority_queue<ListNode*, vector<ListNode*>, Compare>;
    
    static bool push_back(ListNode*& prev, ListNode* node) {
        if (!prev) return false;

        prev->next = node;
        prev = node;
        return true;
    }

    static ListNode* pop_front(ListNode*& head) {
        if (!head) return nullptr;
        auto node = head;
        head = head->next;
        return node;
    }

    static ListNode* pop_min(auto&& mins) {
        if (mins.empty()) return nullptr;
        
        auto l1 = mins.top();
        mins.pop();
        
        auto node = pop_front(l1);
        if (l1) mins.push(l1);
        
        return node;
    }
    
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        auto entries = lists | vs::filter([](const auto node) {
            return node;
        }) | rg::to<vector<ListNode*>>();

        MinHeap mins(entries.begin(), entries.end());
        ListNode* head = pop_min(mins);
        ListNode* tail = head;
        while (!mins.empty()) {
            auto node = pop_min(mins);
            if (!node) break;
            push_back(tail, node);
        }
        return head;
    }
};
