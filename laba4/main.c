#include <stdio.h>
#include <stdlib.h>
#include "printtree.c"  

// Создание узла

struct Node* createNode(int key) {
    struct Node* node = malloc(sizeof(struct Node));
    node->key = key;
    node->left = node->right = NULL;
    return node;
}


//  Вставка в ДДП
struct Node* insert(struct Node* root, int key) {
    if (root == NULL) return createNode(key);

    if (key < root->key)
        root->left = insert(root->left, key);
    else
        root->right = insert(root->right, key);

    return root;
}


//  Чтение дерева из файла
struct Node* loadFromFile(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        printf("Ошибка открытия файла\n");
        return NULL;
    }

    struct Node* root = NULL;
    int x;

    while (fscanf(f, "%d", &x) == 1) {
        root = insert(root, x);
    }

    fclose(f);
    return root;
}


// 4. Высота дерева (корень = уровень 0)
int treeHeight(struct Node* root) {
    if (!root) return -1;
    int lh = treeHeight(root->left);
    int rh = treeHeight(root->right);
    return (lh > rh ? lh : rh) + 1;
}


// 6. Удаление всего дерева
void deleteTree(struct Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    free(root);
}


// 5. Удаление всех узлов на уровне k
struct Node* removeLevel(struct Node* root, int level, int target) {
    if (!root) return NULL;

    if (level == target) {
        // целиком удалить поддерево
        deleteTree(root);
        return NULL;
    }

    root->left  = removeLevel(root->left,  level + 1, target);
    root->right = removeLevel(root->right, level + 1, target);

    return root;
}


// 7. MAIN
int main() {
    struct Node* root = loadFromFile("input.txt");

    printf("Дерево до удаления:\n");
    printTree(root, NULL, 0);

    int H = treeHeight(root);
    printf("\nВысота дерева H = %d\n", H);

    int target = H / 2;
    printf("Удаляем уровень %d\n\n", target);

    root = removeLevel(root, 0, target);

    printf("Дерево после удаления:\n");
    printTree(root, NULL, 0);

    deleteTree(root);
    return 0;
}
