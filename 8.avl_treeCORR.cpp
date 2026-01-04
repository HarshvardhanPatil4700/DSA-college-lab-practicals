#include <iostream>
#include <string>
using namespace std;

class dict {
    string keyword, meaning;
    dict *left, *right;

    // Helper Methods
    dict* add(dict* root, string keyword, string meaning);
    void inOrderDisplay(dict* root);
    dict* remove(dict* root, string keyword, bool& found);
    dict* findMin(dict* root);
    dict* find(dict* root, string keyword, bool& found);
    dict* update(dict* root, string keyword, bool& found);

    void inputDetails(string& keyword, string& meaning);

public:
    dict* root;
    dict() : root(nullptr), left(nullptr), right(nullptr) {}

    void addKeyword();
    void display();
    void removeKeyword();
    void findKeyword();
    void updateKeyword();
};

// Add a new node to the BST
dict* dict::add(dict* root, string keyword, string meaning) {
    if (!root) {
        dict* newNode = new dict();
        newNode->keyword = keyword;
        newNode->meaning = meaning;
        newNode->left = newNode->right = nullptr;
        return newNode;
    }

    if (keyword.compare(root->keyword) < 0)
        root->left = add(root->left, keyword, meaning);
    else if (keyword.compare(root->keyword) > 0)
        root->right = add(root->right, keyword, meaning);
    else
        cout << "Keyword already exists in the dictionary.\n";

    return root;
}

// Display the BST in-order
void dict::inOrderDisplay(dict* root) {
    if (root) {
        inOrderDisplay(root->left);
        cout << root->keyword << ": " << root->meaning << "\n";
        inOrderDisplay(root->right);
    }
}

// Remove a node from the BST
dict* dict::remove(dict* root, string keyword, bool& found) {
    if (!root) {
        cout << "Keyword not found.\n";
        found = false;
        return nullptr;
    }

    if (keyword.compare(root->keyword) < 0) {
        root->left = remove(root->left, keyword, found);
    } else if (keyword.compare(root->keyword) > 0) {
        root->right = remove(root->right, keyword, found);
    } else {
        // Node found
        found = true;
        if (!root->left && !root->right) {
            delete root;
            return nullptr;
        } else if (!root->left) {
            dict* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            dict* temp = root->left;
            delete root;
            return temp;
        } else {
            dict* temp = findMin(root->right);
            root->keyword = temp->keyword;
            root->meaning = temp->meaning;
            root->right = remove(root->right, temp->keyword, found);
        }
    }
    return root;
}

// Find the minimum node in the BST
dict* dict::findMin(dict* root) {
    while (root && root->left)
        root = root->left;
    return root;
}

// Find a node in the BST
dict* dict::find(dict* root, string keyword, bool& found) {
    if (!root) {
        found = false;
        return nullptr;
    }

    if (keyword.compare(root->keyword) == 0) {
        found = true;
        return root;
    } else if (keyword.compare(root->keyword) < 0) {
        return find(root->left, keyword, found);
    } else {
        return find(root->right, keyword, found);
    }
}

// Update the meaning of a keyword
dict* dict::update(dict* root, string keyword, bool& found) {
    dict* node = find(root, keyword, found);
    if (found) {
        cout << "Enter the new meaning of the keyword: ";
        getline(cin, node->meaning);
    }
    return root;
}

// Get input details for a keyword and its meaning
void dict::inputDetails(string& keyword, string& meaning) {
    cout << "Enter the keyword: ";
    cin >> keyword;
    cin.ignore(); // Clear the newline character
    cout << "Enter the meaning: ";
    getline(cin, meaning);
}

// Public methods
void dict::addKeyword() {
    string keyword, meaning;
    inputDetails(keyword, meaning);
    root = add(root, keyword, meaning);
}

void dict::display() {
    if (root) {
        cout << "Dictionary contents:\n";
        inOrderDisplay(root);
    } else {
        cout << "The dictionary is empty.\n";
    }
}

void dict::removeKeyword() {
    string keyword;
    cout << "Enter the keyword to remove: ";
    cin >> keyword;
    bool found = false;
    root = remove(root, keyword, found);
    if (found) {
        cout << "Keyword removed successfully.\n";
    }
}

void dict::findKeyword() {
    string keyword;
    cout << "Enter the keyword to find: ";
    cin >> keyword;
    bool found = false;
    dict* result = find(root, keyword, found);
    if (found) {
        cout << "Keyword found: " << result->keyword << " - " << result->meaning << "\n";
    }
}

void dict::updateKeyword() {
    string keyword;
    cout << "Enter the keyword to update: ";
    cin >> keyword;
    cin.ignore(); // Clear the newline character
    bool found = false;
    root = update(root, keyword, found);
    if (found) {
        cout << "Keyword updated successfully.\n";
    }
}

int main() {
    dict d;
    int choice;

    do {
        cout << "\n*** Dictionary Menu ***\n"
             << "1. Add Keyword\n"
             << "2. Display Dictionary\n"
             << "3. Remove Keyword\n"
             << "4. Find Keyword\n"
             << "5. Update Keyword\n"
             << "6. Exit\n"
             << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                d.addKeyword();
                break;
            case 2:
                d.display();
                break;
            case 3:
                d.removeKeyword();
                break;
            case 4:
                d.findKeyword();
                break;
            case 5:
                d.updateKeyword();
                break;
            case 6:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);

    return 0;
}
