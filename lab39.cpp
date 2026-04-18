#include "Tree.h"
#include <iostream>

using namespace std;

void showMenu() {
  cout << "\n МЕНЮ \n\n";
  cout << "1. Створити BST (N елементів)\n";
  cout << "2. Вивести дерево на екран\n";
  cout << "3. Додати новий елемент (BST)\n";
  cout << "4. Збалансувати дерево\n";
  cout << "5. Видалити вузол (будь-який тип)\n";
  cout << "6. Видалити гілку\n";
  cout << "7. Кількість вузлів з 2-ма дітьми\n";
  cout << "0. Вихід\n";
  cout << "--------------------------\n";
  cout << "Ваш вибір: ";
}

int main() {

  Node *root = nullptr;
  int choice, val, n;

  do {
    showMenu();
    if (!(cin >> choice))
      break;

    switch (choice) {
    case 1:
      if (root)
        deleteTree(root);
      cout << "Введіть кількість елементів: ";
      cin >> n;
      root = createTree(n, true);
      break;
    case 2:
      cout << "\nСтруктура дерева (повернута на 90 градусів):\n";
      printTree(root, 0);
      break;
    case 3:
      cout << "Введіть число: ";
      cin >> val;
      root = insert(root, val);
      break;
    case 4:
      root = balanceTree(root);
      cout << "Дерево збалансовано.\n";
      break;
    case 5:
      cout << "Введіть значення для видалення: ";
      cin >> val;
      root = removeNode(root, val);
      break;
    case 6:
      cout << "Введіть значення кореня гілки: ";
      cin >> val;
      root = deleteBranch(root, val);
      break;
    case 7:
      cout << "Вузлів з двома дітьми: " << countNodesWithTwoChildren(root)
           << endl;
      break;
    case 0:
      cout << "Завершення роботи.\n";
      break;
    default:
      cout << "Невірний вибір!\n";
    }
  } while (choice != 0);

  deleteTree(root);
  return 0;
}