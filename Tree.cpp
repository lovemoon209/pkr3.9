#include "Tree.h"
#include <iostream>

using namespace std;

Node::Node(int value) : data(value), left(nullptr), right(nullptr) {}

Node *insert(Node *root, int value) { // add element
  if (root == nullptr)
    return new Node(value);
  if (value < root->data)
    root->left = insert(root->left, value);
  else if (value > root->data)
    root->right = insert(root->right, value);
  return root;
}

Node *findMin(Node *root) { // find min
  while (root && root->left != nullptr)
    root = root->left;
  return root;
}

void printTree(Node *root, int space, int currentTarget) { // print
  if (root == nullptr)
    return;
  space += 5;
  printTree(root->right, space, currentTarget);
  cout << endl;
  for (int i = 5; i < space; i++)
    cout << "  ";
  cout << root->data << "\n";
  printTree(root->left, space, currentTarget);
}

void deleteTree(Node *root) { // delete from memory
  if (root == nullptr)
    return;
  deleteTree(root->left);
  deleteTree(root->right);
  delete root;
}

Node *createTree(int n, bool isSearchTree) { // create
  Node *root = nullptr;
  for (int i = 0; i < n; i++) {
    int val;
    cout << "Елемент " << i + 1 << ": ";
    cin >> val;
    root = insert(root, val);
  }
  return root;
}

void storeInVector(Node *root, vector<Node *> &nodes) { // balense
  if (root == nullptr)
    return;
  storeInVector(root->left, nodes);
  nodes.push_back(root);
  storeInVector(root->right, nodes);
}

Node *buildBalancedTree(vector<Node *> &nodes, int start, int end) {
  if (start > end)
    return nullptr;
  int mid = (start + end) / 2;
  Node *root = nodes[mid];
  root->left = buildBalancedTree(nodes, start, mid - 1);
  root->right = buildBalancedTree(nodes, mid + 1, end);
  return root;
}

Node *balanceTree(Node *root) { // balense
  if (!root)
    return nullptr;
  vector<Node *> nodes;
  storeInVector(root, nodes);
  return buildBalancedTree(nodes, 0, nodes.size() - 1);
}

Node *removeNode(Node *root, int key) { // delete node
  if (root == nullptr)
    return root;

  if (key < root->data)
    root->left = removeNode(root->left, key);
  else if (key > root->data)
    root->right = removeNode(root->right, key);
  else {
    if (root->left == nullptr) {
      Node *temp = root->right;
      delete root;
      return temp;
    } else if (root->right == nullptr) {
      Node *temp = root->left;
      delete root;
      return temp;
    }
    Node *temp = findMin(root->right);
    root->data = temp->data;
    root->right = removeNode(root->right, temp->data);
  }
  return root;
}

Node *deleteBranch(Node *root, int key) { // delete all node
  if (root == nullptr)
    return nullptr;
  if (root->data == key) {
    deleteTree(root);
    return nullptr;
  }
  root->left = deleteBranch(root->left, key);
  root->right = deleteBranch(root->right, key);
  return root;
}

int countNodesWithTwoChildren(Node *root) { // count element
  if (root == nullptr)
    return 0;
  int current = (root->left && root->right) ? 1 : 0;
  return current + countNodesWithTwoChildren(root->left) +
         countNodesWithTwoChildren(root->right);
}