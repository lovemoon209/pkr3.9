#include "Tree.h"
#include <gtest/gtest.h>

// Тест створення та вставки
TEST(BinaryTreeTest, InsertionTest) {
  Node *root = nullptr;
  root = insert(root, 50);
  root = insert(root, 30);
  root = insert(root, 70);

  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->data, 50);
  EXPECT_EQ(root->left->data, 30);
  EXPECT_EQ(root->right->data, 70);

  deleteTree(root);
}

// Тест варіанту 13 (Вузли з двома дітьми)
TEST(BinaryTreeTest, CountTwoChildrenTest) {
  Node *root = nullptr;
  // Створюємо дерево:
  //      50 (має 2 дітей)
  //     /  \
  //   30    70 (має 1 дитину)
  //   / \     \
  // 20  40    80
  root = insert(root, 50);
  root = insert(root, 30);
  root = insert(root, 70);
  root = insert(root, 20);
  root = insert(root, 40);
  root = insert(root, 80);

  // Вузли з двома дітьми тут: 50 та 30. Разом 2.
  EXPECT_EQ(countNodesWithTwoChildren(root), 2);

  deleteTree(root);
}

// Тест видалення вузла без дітей (Завдання 6)
TEST(BinaryTreeTest, DeleteLeafTest) {
  Node *root = nullptr;
  root = insert(root, 50);
  root = insert(root, 30);

  root = removeNode(root, 30);

  EXPECT_EQ(root->left, nullptr);
  deleteTree(root);
}

// Тест видалення вузла з двома дітьми (Завдання 8)
TEST(BinaryTreeTest, DeleteNodeWithTwoChildren) {
  Node *root = nullptr;
  root = insert(root, 50);
  root = insert(root, 30);
  root = insert(root, 70);
  root = insert(root, 60);
  root = insert(root, 80);

  // Видаляємо корінь 70 (має дітей 60 та 80)
  root = removeNode(root, 70);

  // Перевіряємо, чи дерево залишилося валідним BST
  EXPECT_EQ(root->right->data, 80);
  EXPECT_EQ(root->right->left->data, 60);

  deleteTree(root);
}

// Тест збалансування (Завдання 5)
TEST(BinaryTreeTest, BalancingTest) {
  Node *root = nullptr;
  // Створюємо "вироджене" дерево (лінію)
  root = insert(root, 10);
  root = insert(root, 20);
  root = insert(root, 30);
  root = insert(root, 40);
  root = insert(root, 50);

  root = balanceTree(root);

  // Після балансування корінь має бути середнім елементом (30)
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->data, 30);
  EXPECT_EQ(root->left->data, 10); // Або 20 залежно від mid

  deleteTree(root);
}

// Тест видалення гілки (Завдання 9)
TEST(BinaryTreeTest, DeleteBranchTest) {
  Node *root = nullptr;
  root = insert(root, 50);
  root = insert(root, 30);
  root = insert(root, 20);
  root = insert(root, 40);

  // Видаляємо гілку 30 (разом з 20 та 40)
  root = deleteBranch(root, 30);

  EXPECT_NE(root, nullptr);
  EXPECT_EQ(root->left, nullptr);
  EXPECT_EQ(root->data, 50);

  deleteTree(root);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}