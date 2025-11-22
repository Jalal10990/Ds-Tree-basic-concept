#include <iostream>
using namespace std;

struct bst {
    int id;
    bst *left;
    bst *right;
    bst(int v) : id(v), left(nullptr), right(nullptr) {}
};

bst *root = nullptr;

void insert(int a) {
    bst *curr = new bst(a);
    if (root == nullptr) {
        root = curr;
        return;
    }
    bst *p = root;
    bst *q = nullptr;
    while (p != nullptr) {
        q = p;
        if (curr->id > p->id) {
            p = p->right;
        } else {
            p = p->left;
        }
    }
    if (curr->id > q->id) {
        q->right = curr;
    } else {
        q->left = curr;
    }
}

void Inorder(bst *node) {
    if (node == nullptr) return;
    Inorder(node->left);
    cout << node->id << " ";
    Inorder(node->right);
}

int main() {
    insert(50);
    insert(30);
    insert(70);
    insert(20);
    insert(40);
    insert(60);
    insert(80);

    cout << "Inorder traversal: ";
    Inorder(root);
    cout << endl;

    return 0;
}
