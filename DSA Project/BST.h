#pragma once
#include <iostream>
using namespace std;
struct TreeNode
{
    int businessID;
    TreeNode* left;
    TreeNode* right;
};
class BST
{
private:
    TreeNode* root;
    TreeNode* insert(TreeNode* node, int id)
    {
        if (node == NULL)
        {
            TreeNode* newNode = new TreeNode;
            newNode->businessID = id;
            newNode->left = NULL;
            newNode->right = NULL;
            return newNode;
        }
        if (id < node->businessID)
        {
            node->left = insert(node->left, id);
        }
        else if (id > node->businessID)
        {
            node->right = insert(node->right, id);
        }
        return node;
    }
    bool search(TreeNode* node, int id)
    {
        if (node == NULL)
        {
            return false;
        }
        if (node->businessID == id)
        {
            return true;
        }
        if (id < node->businessID)
        {
            return search(node->left, id);
        }
        return search(node->right, id);
    }
    void inorder(TreeNode* node)
    {
        if (node == NULL)
        {
            return;
        }
        inorder(node->left);
        cout << node->businessID << " ";
        inorder(node->right);
    }
    void destroyTree(TreeNode* node)
    {
        if (node == NULL)
        {
            return;
        }
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
public:
    BST()
    {
        root = NULL;
    }
    bool insertID(int id)
    {
        if (searchID(id))
        {
            return false;
        }
        root = insert(root, id);
        return true;
    }
    bool searchID(int id)
    {
        return search(root, id);
    }
    void displayIDs()
    {
        if (root == NULL)
        {
            cout << "Tree is empty." << endl;
            return;
        }
        cout << "Business IDs: ";
        inorder(root);
        cout << endl;
    }
    ~BST()
    {
        destroyTree(root);
    }
};