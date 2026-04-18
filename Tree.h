#ifndef TREE_H
#define TREE_H

#include <vector>

struct Node {
  int data;
  Node *left;
  Node *right;

  Node(int value);
};

Node *insert(Node *root, int value);
Node *findMin(Node *root);
void printTree(Node *root, int space, int currentTarget = -1e9);
void deleteTree(Node *root);

Node *createTree(int n, bool isSearchTree);
Node *balanceTree(Node *root);
Node *removeNode(Node *root, int key);
Node *deleteBranch(Node *root, int key);

int countNodesWithTwoChildren(Node *root);

#endif