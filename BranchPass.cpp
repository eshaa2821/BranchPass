 #include <iostream>
#include <string>
#include <queue>
#include <fstream>

using namespace std;
struct passwordnode{ // for binary search tree 
    string website;
    string username;
    string password;
    passwordnode* left;
    passwordnode* right;
    passwordnode* parent;
    passwordnode(string web, string user, string pass) {
        website = web;
        username = user;
        password = pass;
        left = nullptr;
        right = nullptr;
        parent = nullptr;
    }
};
struct UserNode { // for creating new account
    string username;
    string password;
    UserNode* nextuser; 
     passwordnode* vaultRoot;
    
    UserNode(string u, string p) {
        username = u;
        password = p;
        nextuser = nullptr; 
        vaultRoot = nullptr;
    }
};

UserNode* Head = nullptr;
int countUsers() {
    int count = 0;
    UserNode* current = Head;
    while (current != nullptr) {
        count++;
        current = current->nextuser;
    }
    return count;
} 
 void saveUsers() { // to write and save registered user 
    ofstream file("users.txt");
    if (!file.is_open()) {
        cout << "\n Could not save users.txt\n";
        return;
    }

    UserNode* current = Head;
    while (current != nullptr) {
        file << current->username << '\n' << current->password << '\n';
        current = current->nextuser;
    }
    file.close();
}

 void loadUsers() { // to read from file 
    ifstream file("users.txt");
    if (!file.is_open()) return;

    string name, pass;
    while (getline(file, name) && getline(file, pass)) {
        UserNode* current = Head;
        bool exists = false;

        while (current != nullptr) {
            if (current->username == name) {
                exists = true;
                break;
            }
            current = current->nextuser;
        }

        if (!exists) {
            UserNode* newuser = new UserNode(name, pass);
            newuser->nextuser = Head;
            Head = newuser;
        }
    }
       file.close(); 
}

void registerAccount(string name, string pass) { // to find if the account already extis or not 
    UserNode* current = Head;
    while (current != nullptr) {
        if (current->username == name) {
            cout << "\nUsername already exists!\n";
            return;
        }
        current = current->nextuser;
    }
    
    UserNode* newuser = new UserNode(name, pass);
    newuser->nextuser = Head;
    Head = newuser;
    
    cout << "\n Success! Account created for : " << name << endl;
    saveUsers();
}

 UserNode* loginAccount(string name, string pass) {
    UserNode* current = Head;
    while (current != nullptr) {
        if (current->username == name && current->password == pass) {
            cout << "\n Access Granted! Welcome back, " << name << "!\n";
            return  current;
        }
        current = current->nextuser;
    }
    cout << "\n Access Denied!\n";
    return nullptr;
}
 void insert(passwordnode*& root, string websiteName, string username, string password) {
    passwordnode* newnode = new passwordnode(websiteName, username, password);
    passwordnode* parentnode = nullptr;
    passwordnode* currentnode = root;

    // Walk down the tree to find the correct empty spot alphabetically 
    while (currentnode != nullptr) {
        parentnode = currentnode;
        if (websiteName < currentnode->website) {
            currentnode = currentnode->left;
        } else if (websiteName > currentnode->website) {
            currentnode = currentnode->right;
        } else {
            cout << "\n Website already exists in your vault!\n";
            delete newnode; 
            return;
        }
    }

    // Attach the new node to its parent (or make it root if tree was empty) 
    newnode->parent = parentnode;
    if (parentnode == nullptr) {
        root = newnode;
    } else if (websiteName < parentnode->website) {
        parentnode->left = newnode;
    } else {
        parentnode->right = newnode;
    }
    
    cout << "\n Credential secured successfully! Your password is safe, your memory is free " << websiteName << " is add in your  BST vault" << endl;
}

passwordnode* searchBST(passwordnode* root, string websitename) {
    passwordnode* currentnode = root;
    while (currentnode != nullptr && currentnode->website != websitename) {
        if (websitename < currentnode->website) {
            currentnode = currentnode->left;
        } else {
            currentnode = currentnode->right;
        }
    }
    return currentnode;
}

void searchCredential(UserNode* user, string websitename) {
    passwordnode* foundnode = searchBST(user->vaultRoot, websitename);
    
    if (foundnode != nullptr) {
        cout << "\n=========================================\n";
        cout << "         CREDENTIAL FOUND (BST)          \n";
        cout << "=========================================\n";
        cout << " Website : " << foundnode->website << endl;
        cout << " Username: " << foundnode->username << endl;
        cout << " Password: " << foundnode->password << endl;
        cout << "=========================================\n";
    } else {
        cout << "\n No entry found for website: " << websitename << endl;
    }}
   
    passwordnode* treeMinimum(passwordnode* node) {
    while (node != nullptr && node->left != nullptr)
        node = node->left;
    return node;
}

void deleteCredential(passwordnode*& root, string websiteName) {
    // Base Case: Reached the bottom and if didn't find the website
    if (root == nullptr) {
        cout << "\n Website not found in your vault.\n";
        return;
    }

    // Keep searching left or right
    if (websiteName < root->website) {
        deleteCredential(root->left, websiteName);
        if (root->left) root->left->parent = root;
    } 
    else if (websiteName > root->website) {
        deleteCredential(root->right, websiteName);
        if (root->right) root->right->parent = root;
    } 
    else {
        
        // No left child
        if (root->left == nullptr) {
            passwordnode* temp = root;
            root = root->right;
            if (root) root->parent = temp->parent;
            delete temp;
            cout << "\n Deleted " << websiteName << " from your vault.\n";
        }
        //No right child
        else if (root->right == nullptr) {
            passwordnode* temp = root;
            root = root->left;
            if (root) root->parent = temp->parent;
            delete temp;
            cout << "\n Deleted " << websiteName << " from your vault.\n";
        }
        // Two children
        else {
            passwordnode* successor = treeMinimum(root->right);
            root->website = successor->website;
            root->username = successor->username;
            root->password = successor->password;

            // Delete the duplicate successor (Notice: we don't print a second message here!)
            deleteCredential(root->right, successor->website);
            if (root->right) root->right->parent = root;
        }
    }
}

 
void displayVault(UserNode* user) {
    if (user->vaultRoot == nullptr) {
        cout << "\n  Your BranchPass vault is currently empty.\n";
        return;
    }

    queue<passwordnode*> q; 
    q.push(user->vaultRoot);

    cout << "\n==================================================\n";
    cout << "     YOUR BRANCHPASS VAULT (LEVEL-ORDER)          \n";
    cout << "==================================================\n";
    
    int count = 1;
    while (!q.empty()) {
        passwordnode* current = q.front();
        q.pop();

        cout << " " << count << ". Website: " << current->website 
             << " | Username: " << current->username << endl;
        count++;

        if (current->left)  q.push(current->left);
        if (current->right) q.push(current->right);
    }
    cout << "==================================================\n";
}
void saveVaultToFile(passwordnode* root, ofstream& file) { // to save every BST node into the user';s file
    if (root == nullptr) {
        return;
    }

    saveVaultToFile(root->left, file);

    file << root->website << '\n';
    file << root->username << '\n';
    file << root->password << '\n';

    saveVaultToFile(root->right, file);
}
void saveVault(UserNode* user) {      // every user get their separate vault fail
    string filename = user->username + "_vault.txt";
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "\n Could not save your vault file.\n";
        return;
    }

    saveVaultToFile(user->vaultRoot, file);
    file.close();

    cout << "\n Vault saved successfully.\n";
}
void loadVault(UserNode* user) { // 
    
    if (user->vaultRoot != nullptr) {
        return;
    }

    string filename = user->username + "_vault.txt";
    ifstream file(filename);

    if (!file.is_open()) {
        return;
    }

    string website, username, password;

    while (getline(file, website) &&
           getline(file, username) &&
           getline(file, password)) {
        insert(user->vaultRoot, website, username, password);
    }

    file.close();
    cout << "\n[+] Your saved vault has been loaded.\n";
}
  
int main() {
   loadUsers(); 
    int choice = 0;
    string u, p;

    while (choice != 3) {
        cout << "\n=========================================\n";
        cout << "    WELLCOME TO BRANCHPASS VAULT SYSTEM     \n";
        cout << "=========================================\n";
        cout << "1. Register New Account\n";
        cout << "2. Login to Account\n";
        cout << "3. Exit\n";
        cout << "Enter your choice (1-3): ";
        
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            cout << "Enter new username: ";
            getline(cin, u);
            cout << "Enter new password: ";
            getline(cin, p);
            registerAccount(u, p);
        }
        else if (choice == 2) {
            cout << "Enter username: ";
            getline(cin, u);
            cout << "Enter password: ";
            getline(cin, p);
            
            
            UserNode* currentuser = loginAccount(u, p);
            
            
            if (currentuser != nullptr) {

                loadVault(currentuser);

                int vaultChoice = 0;
                string site, user, pass;

                while (vaultChoice != 5) {
                    cout << "\n--- " << currentuser->username << "'s Vault ---\n";
                    cout << "1. Add Website Password\n";
                    cout << "2. Search Website\n";
                    cout << "3. Delete Website\n";
                    cout << "4. View All Websites\n";
                    cout << "5. Logout\n";
                    cout << "Enter your choice (1-5): ";
                    
                    cin >> vaultChoice;
                    cin.ignore();

                    if (vaultChoice == 1) {
                        cout << "Enter website: ";
                        getline(cin, site);
                        cout << "Enter username: ";
                        getline(cin, user);
                        cout << "Enter password: ";
                        getline(cin, pass);
                        insert(currentuser->vaultRoot, site, user, pass);
                        saveVault(currentuser);

                    }
                    else if (vaultChoice == 2) {
                        cout << "Enter website to search: ";
                        getline(cin, site);
                        searchCredential(currentuser, site);
                    }
                    else if (vaultChoice == 3) {
                        cout << "Enter website to delete: ";
                        getline(cin, site);
                        deleteCredential(currentuser->vaultRoot, site);
                        saveVault(currentuser);

                    }
                    else if (vaultChoice == 4) {
                        displayVault(currentuser);
                    }
                    else if (vaultChoice == 5) {
                        saveVault(currentuser);

                        cout << "\n Logged out.\n";
                    }
                    else {
                        cout << "\n Invalid choice. Try again.\n";
                    }
                }
            }
        }
        else if (choice == 3) {
       cout << "\n Thank you for using BranchPass.\n";
        }

        else  {
            cout << "\n Invalid choice. Try again.\n";
        }
    }
        return 0;
    }
   