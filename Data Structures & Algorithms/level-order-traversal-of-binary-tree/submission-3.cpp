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
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> levels;
        auto dfs = [&levels](this auto&& self, TreeNode* root, int level) {
            if (!root) return;
            levels.resize(std::max(levels.size(), static_cast<unsigned long>(level+1)));
            levels[level].push_back(root->val);
            self(root->left, level+1);
            self(root->right, level+1);
        };

        dfs(root,0);
        return levels;
    }
};
