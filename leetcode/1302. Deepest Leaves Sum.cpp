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
    int deepestLeavesSum(TreeNode* root) {
        return dfs(root).second;
    }

private:
    pair<int, int> dfs(TreeNode *root) {
        if(!root)
            return {0, 0};
        else if(!root->left && !root->right)
            return {0, root->val};

        auto left = dfs(root->left);
        auto right = dfs(root->right);

        ++left.first;
        ++right.first;

        if(left.first == right.first)
            left.second += right.second;

        return max(left, right);
    }
};