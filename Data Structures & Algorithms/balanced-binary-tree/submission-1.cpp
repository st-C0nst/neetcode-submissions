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
    bool isBalanced(TreeNode* root) {
        auto is_balanced = [](this auto&& self,TreeNode* root) -> pair<bool,int> {
            if (!root) return {true, 0};
            auto [lb, l_height] = self(root->left);
            auto [rb, r_height] = self(root->right);
            auto height = 1 + std::max(r_height, l_height);
            if (!lb || !rb || abs(l_height - r_height) > 1) return {false, height};
            return {true, height};
        };
        return is_balanced(root).first;
    }
};
