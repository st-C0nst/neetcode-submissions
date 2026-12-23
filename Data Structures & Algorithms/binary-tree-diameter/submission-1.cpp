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
    int max_diam(TreeNode* root, int& max_diameter) {
        if (!root) return 0;

        auto left_leg = max_diam(root->left, max_diameter);
        auto right_leg = max_diam(root->right, max_diameter);
        max_diameter = std::max(left_leg+right_leg, max_diameter);
        return max(left_leg+1,right_leg+1);
    }
    int diameterOfBinaryTree(TreeNode* root) {
        int diameter{0};
        max_diam(root,diameter);
        return diameter;
    }
};
