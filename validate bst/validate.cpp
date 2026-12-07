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
    bool isValidBST(TreeNode* root) {
        return validate(root,LLONG_MIN,LLONG_MAX);
    }
private:
    bool validate(TreeNode* root, long long min, long long max){
        if(root == nullptr){
            return true;
        }
        long long minimum = min;
        long long maximum = max;
        if(root->val > minimum){
            minimum = root->val;
        }
        if(root->val < maximum){
            maximum = root->val;
        }
        if(root->left == nullptr && root->right == nullptr){
            return 1;
        }
                if(root->left == nullptr && root->right != nullptr){
            // Use 'minimum' for right child AND check against outer 'max'
            if(minimum < root->right->val && root->right->val < max){
                return validate(root->right,minimum,max);
            }
            else{
                return 0;
            }
        }
        else if(root->right == nullptr && root->left != nullptr){
            // Use 'maximum' for left child AND check against outer 'min'
            if(maximum > root->left->val && root->left->val > min){
                return validate(root->left,min,maximum);
            }
            else{
                return 0;
            }
        }
        else{
            // Apply both fixes to the two-child case
            if(maximum > root->left->val && root->left->val > min &&
               minimum < root->right->val && root->right->val < max){
                return ((validate(root->left,min,maximum)) && (validate(root->right,minimum,max)));
            }else{
                return 0;
            }
        }

    }
};