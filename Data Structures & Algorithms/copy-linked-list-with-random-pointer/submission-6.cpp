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
        while (head) {
            m_copies[head] = new Node(head->val);
            head = head->next;
        }
    }
    Node* copyRandomList(Node* head) {
        copy_nodes(head);
        auto* curr = head;
        while (curr) {
            auto copy = m_copies[curr];
            copy->random = m_copies[curr->random];
            copy->next = m_copies[curr->next];
            
            curr = curr->next;
        }
        return m_copies[head];
    }
private:
    std::unordered_map<Node*, Node*> m_copies;
};
