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
#include <print>
namespace rg = std::ranges;
namespace vs = std::views;
class Solution {
public:
    using List = pair<ListNode*, ListNode*>;
    static List reverse_range(ListNode* begin, ListNode* end=nullptr) {
        auto new_tail = begin;
        auto curr = begin;
        ListNode* next = nullptr, *prev = nullptr;
        while (curr != end) {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        return {prev, new_tail};
    }
    static List join_two_lists(ListNode* h1, ListNode* t1, ListNode* h2, ListNode* t2) {
        if (!h1) return {h2, t2};
        if (!h2) return {h1, t1};

        t1->next = h2;
        return {h1, t2};
    }
    static std::optional<List> pop_k_chunk(ListNode*& head, const int k) {
        auto new_head = head;
        ListNode* curr = head;
        ListNode* prev = nullptr;
        for (int i = 0; i < k; ++i) {
            if (!curr) return {};
            prev = curr;
            curr = curr->next;
        }
        // split the list
        prev->next = nullptr;
        head = curr;
        return List{new_head, prev};
    }
    static void print_list(const List l) {
        auto curr = l.first;
        std::print("[");
        while (curr) {
            std::print("{}, ", curr->val);
            curr = curr->next;
        }
        std::println("]");
    }
    static ListNode* get_tail(auto head) {
        auto curr = head;
        ListNode* prev = nullptr;
        while (curr) {
            prev = curr;
            curr = curr->next;
        }
        return prev;
    }
    ListNode* reverseKGroup(ListNode* head, int k) {
        std::println("test");
        std::vector<List> chunks;
        auto curr = head;
        while (curr) {
            if (auto res = pop_k_chunk(curr, k); res) {
                chunks.push_back(*res);
            }
            else {
                break;
            }
        }
        for (auto& l : chunks) {
            l = reverse_range(l.first);
        }
        
        // pushback remainder
        chunks.push_back({curr, get_tail(curr)});
        
        auto first = chunks.front();
        for (auto& [h, t] : chunks | vs::drop(1)) {
            first = join_two_lists(first.first, first.second, h,t);
        }
        return first.first;
    }
};
