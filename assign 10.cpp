#include <iostream>
#include <queue>
using namespace std;

// ---------- FILE BST ----------
class FileNode
{
public:
    string fileName;
    FileNode *left, *right;

    FileNode(string name)
    {
        fileName = name;
        left = right = NULL;
    }
};

FileNode* insertFile(FileNode* root, string name)
{
    if (root == NULL)
        return new FileNode(name);

    if (name < root->fileName)
        root->left = insertFile(root->left, name);
    else
        root->right = insertFile(root->right, name);

    return root;
}

bool searchFile(FileNode* root, string name)
{
    if (root == NULL)
        return false;

    if (root->fileName == name)
        return true;

    if (name < root->fileName)
        return searchFile(root->left, name);

    return searchFile(root->right, name);
}

// ---------- FOLDER TREE ----------
class Folder
{
public:
    string name;
    Folder *left, *right;

    Folder(string n)
    {
        name = n;
        left = right = NULL;
    }
};

// Preorder
void preorder(Folder* root)
{
    if (root)
    {
        cout << root->name << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

// Inorder
void inorder(Folder* root)
{
    if (root)
    {
        inorder(root->left);
        cout << root->name << " ";
        inorder(root->right);
    }
}

// Postorder
void postorder(Folder* root)
{
    if (root)
    {
        postorder(root->left);
        postorder(root->right);
        cout << root->name << " ";
    }
}

// Level Order
void levelorder(Folder* root)
{
    if (!root)
        return;

    queue<Folder*> q;
    q.push(root);

    while (!q.empty())
    {
        Folder* temp = q.front();
        q.pop();

        cout << temp->name << " ";

        if (temp->left)
            q.push(temp->left);

        if (temp->right)
            q.push(temp->right);
    }
}

int main()
{
    // Folder Tree
    Folder* root = new Folder("Root");
    root->left = new Folder("Documents");
    root->right = new Folder("Downloads");

    cout << "Preorder Traversal: ";
    preorder(root);

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << "\nPostorder Traversal: ";
    postorder(root);

    cout << "\nLevel Order Traversal: ";
    levelorder(root);

    // File BST
    FileNode* fileRoot = NULL;

    fileRoot = insertFile(fileRoot, "Notes");
    fileRoot = insertFile(fileRoot, "Project");
    fileRoot = insertFile(fileRoot, "Report");

    string searchName = "Project";

    if (searchFile(fileRoot, searchName))
        cout << "\n\nFile Found: " << searchName;
    else
        cout << "\n\nFile Not Found";

    // Binary Heap for Priority Tasks
    priority_queue<string> taskHeap;

    taskHeap.push("SystemUpdate");
    taskHeap.push("Backup");
    taskHeap.push("VirusScan");

    cout << "\nHighest Priority Task: "
         << taskHeap.top();

    return 0;
}
