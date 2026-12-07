#include <vector>
#include <string>

using namespace std;

class Solution {
public:
    vector<string> binaryTreePaths(TreeNode* root) {
      vector<string> result;
      string currentpath = "";
      if(root == nullptr){
        return result;
      }
      else{
        dfs(root,currentpath,result);
      }
      return result;
    }
private:
    void dfs(TreeNode* node, string currentpath, vector<string>& result){
        currentpath += to_string(node->val);
        if(node->left == nullptr && node->right == nullptr){
            result.push_back(currentpath);
            return;
        }
            if(node->left != nullptr){
                dfs(node->left,currentpath + "->",result);
            }
            if(node->right != nullptr){
                dfs(node->right,currentpath + "->",result);
        }
    }
};