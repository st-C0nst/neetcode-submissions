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
    struct Entry {
        Entry(ListNode* node) : value(node->val), head(node) {}
        int value;
        ListNode* head;

        bool operator>(const Entry& other) const {
            return value > other.value;
        }
    };
    using MinHeap = std::priority_queue<Entry, vector<Entry>, std::greater<>>;
    static ListNode* pop_front(ListNode*& head) {
        if (!head) return nullptr;
        auto node = head;
        head = head->next;
        node->next = nullptr;
        return node;
    }
    static ListNode* pop_min(auto&& mins) {
        if (mins.empty()) return nullptr;

        // pop from the min list
        auto node = mins.top(); mins.pop();
        auto front = pop_front(node.head);
        
        // if list not empty
        // repush
        if (node.head) {
            mins.emplace(node.head);
        }
        
        return front;
    }
    
    static void push_back(ListNode*& prev, ListNode* node) {
        if (!prev) return;
        prev->next = node;
        prev = node;
    }
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        auto entries = lists | vs::filter(std::identity{}) | vs::transform([](const auto& ptr) {
            return Entry(ptr);
        }) | rg::to<vector<Entry>>();
        MinHeap mins(entries.begin(), entries.end());
        auto head = pop_min(mins);
        auto tail = head;

        while (!mins.empty()) {
            auto node = pop_min(mins);
            push_back(tail,node);
        }
        return head;
    }
};
