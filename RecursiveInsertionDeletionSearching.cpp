#include <iostream>
using namespace std;

struct BST {
    int marks;
    BST *left;
    BST *right;
};

// Recursive insert: returns the root of the (sub)tree after insertion
BST* insert(BST *root, int marks)
{
    if (root == nullptr) {
        BST *newNode = new BST;
        newNode->marks = marks;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }

    if (marks < root->marks) {
        root->left = insert(root->left, marks);
    } else {
        root->right = insert(root->right, marks);
    }

    return root;
}

// Inorder: left, node, right (prints sorted order)
void inorder(BST *root) {
    if (!root) return;
    inorder(root->left);
    cout << root->marks << " ";
    inorder(root->right);
}

// Preorder: node, left, right
void preorder(BST *root) {
    if (!root) return;
    cout << root->marks << " ";
    preorder(root->left);
    preorder(root->right);
}

// Postorder: left, right, node
void postorder(BST *root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->marks << " ";
}

// Search for a value (returns pointer to node or nullptr)
BST* search(BST *root, int key) {
    if (root == nullptr || root->marks == key) return root;
    if (key < root->marks) return search(root->left, key);
    else return search(root->right, key);
}

// Find minimum value node in a tree (used in deletion)
BST* minValueNode(BST* node) {
    BST* current = node;
    while (current && current->left != nullptr)
        current = current->left;
    return current;
}

// Delete a node with given key and return new root of subtree
BST* deleteNode(BST* root, int key) {
    if (root == nullptr) return root;

    // If the key to be deleted is smaller than root's key, it lies in left subtree
    if (key < root->marks) {
        root->left = deleteNode(root->left, key);
    }
    // If the key to be deleted is greater, it lies in right subtree
    else if (key > root->marks) {
        root->right = deleteNode(root->right, key);
    }
    // key is same as root's key -> this node should be deleted
    else {
        // Node with only one child or no child
        if (root->left == nullptr) {
            BST* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            BST* temp = root->left;
            delete root;
            return temp;
        }

        // Node with two children: get the inorder successor (smallest in right subtree)
        BST* temp = minValueNode(root->right);

        // Copy the inorder successor's content to this node
        root->marks = temp->marks;

        // Delete the inorder successor
        root->right = deleteNode(root->right, temp->marks);
    }
    return root;
}

// Free all nodes
void destroyTree(BST* root) {
    if (!root) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    BST* root = nullptr;
    int choice, value;

    while (true) {
        cout << "\n--- Simple BST Menu ---\n";
        cout << "1. Insert\n2. Search\n3. Delete\n4. Inorder (sorted)\n5. Preorder\n6. Postorder\n7. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                root = insert(root, value);
                cout << value << " inserted.\n";
                break;

            case 2:
                cout << "Enter value to search: ";
                cin >> value;
                if (search(root, value)) cout << value << " found in tree.\n";
                else cout << value << " NOT found.\n";
                break;

            case 3:
                cout << "Enter value to delete: ";
                cin >> value;
                root = deleteNode(root, value);
                cout << "If existed, " << value << " deleted.\n";
                break;

            case 4:
                cout << "Inorder: ";
                inorder(root);
                cout << "\n";
                break;

            case 5:
                cout << "Preorder: ";
                preorder(root);
                cout << "\n";
                break;

            case 6:
                cout << "Postorder: ";
                postorder(root);
                cout << "\n";
                break;

            case 7:
                destroyTree(root);
                cout << "Exiting. Memory freed.\n";
                return 0;

            default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    }

    return 0;
}
