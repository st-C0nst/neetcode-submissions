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
        if (!root) return {};
        vector<vector<int>> res;
        queue<TreeNode*> wv;
        wv.push(root);
        while (!wv.empty()) {
            res.push_back({});
            const auto wv_size = wv.size();
            for (int i = 0; i < wv_size; ++i) {
                auto node = wv.front(); wv.pop();
                res.back().push_back(node->val);

                if (node->left) {
                    wv.push(node->left);
                }
                if (node->right) {
                    wv.push(node->right);
                }
            }
        }
        return res;
    }
};
