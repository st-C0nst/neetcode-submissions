/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
    static bool same_tree(TreeNode* q, TreeNode* p) {
        if (!q && !p) return true;
        if (!q || !p) return false;

        return q->val == p->val && same_tree(q->right, p->right) && same_tree(q->left, p->left);
    }
    bool isSubtree(TreeNode* root, TreeNode* subRoot) {
        if (same_tree(root, subRoot)) return true;
        if (!root) return false;
        auto left_same = isSubtree(root->left, subRoot);
        auto right_same = isSubtree(root->right, subRoot);
        if (left_same || right_same) return true;
        return false;
    }
};
