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
    bool hasPathSum(TreeNode* root, int targetSum) {
        vector<int> pathsums;
        if(root == nullptr){
            return 0;
        }
        else{
            dfs(root,0,pathsums);
        }
        for(int i = 0; i < pathsums.size(); i++){
            if(pathsums[i] == targetSum){
                return 1;
            }
        }
        return 0;
    }
private:
    void dfs(TreeNode* node, int currentsum, vector<int>& pathsums){
        currentsum+= node->val;
        if(node->left == nullptr && node->right == nullptr){
            pathsums.push_back(currentsum);
            return;
        }
            if(node->left != nullptr){
                dfs(node->left,currentsum,pathsums);
            }
            if(node->right != nullptr){
                dfs(node->right,currentsum,pathsums);
        }
    }
};