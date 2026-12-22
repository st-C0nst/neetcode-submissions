/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
*/

class Solution {
public:
    void copy_nodes(Node* head) {
        for (auto curr = head; curr; curr = curr->next) {
            auto* copy = new Node(curr->val);
            copy->next = curr->random;
            curr->random = copy;
        }
    }

    Node* get_copy(Node* node) {
        if (!node) return nullptr;
        return node->random;
    }
    
    Node* copyRandomList(Node* head) {
        copy_nodes(head);
        
        for (auto* curr = head; curr; curr = curr->next) {
            auto copy = get_copy(curr);
            auto cp_rand = get_copy(copy->next);

            copy->random = cp_rand;
            copy->next = get_copy(curr->next);
        }
        return get_copy(head);
    }
private:
};

// if next points to og random, and og random points to its copy, we now have a quick way to do mappings