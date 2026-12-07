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
    TreeNode* pruneTree(TreeNode* root) {
        if(hasa1child(root)){
            prune(root);
            return root;
        }else{
            return nullptr;
        }
    }
private:
    bool hasa1child(TreeNode* root){
        if(root == nullptr){
            return 0;
        }
        if(root->val == 1){
            return true;
        }
        if(root->left && root->right){
                return(hasa1child(root->left) || (hasa1child(root->right)));
            }else{
                if(root->left){
                    return hasa1child(root->left);
                }else{
                    if(root->right){return hasa1child(root->right);}
                    else{
                        return 0;
                    }
                }
            }
    }
    void prune(TreeNode* root){
        //Assumes root has a 1 child.
        if(!hasa1child(root->left)){
            root->left = nullptr;
        }else{
            prune(root->left);
        }
        if(!hasa1child(root->right)){
            root->right = nullptr;
        }else{
            prune(root->right);
        }
    }
};