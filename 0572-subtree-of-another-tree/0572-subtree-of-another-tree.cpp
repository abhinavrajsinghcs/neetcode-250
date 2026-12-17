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
  bool isIdentical(TreeNode* r1, TreeNode* r2) {
        if(!r1 || !r2) return r1==r2;
        return r1->val==r2->val && isIdentical(r1->left,r2->left) && isIdentical(r1->right,r2->right);
    }
    bool isSubtree(TreeNode* root, TreeNode* subRoot) {
        if(!root && subRoot) return false;
        if(!subRoot) return true;
        return isIdentical(root,subRoot) || isSubtree(root->left,subRoot) || isSubtree(root->right,subRoot) ;
    }
};