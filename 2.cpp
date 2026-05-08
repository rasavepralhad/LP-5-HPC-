#include <iostream>
#include <queue>
#include <omp.h>
using namespace std;

class node
{
public:
    int data;
    node *left, *right;
};

node *insert(node *root, int data)
{
    if (!root)
    {
        root = new node;
        root->data = data;
        root->left = root->right = NULL;
        return root;
    }

    queue<node *> q;
    q.push(root);

    while (!q.empty())
    {
        node *temp = q.front();
        q.pop();

        if (!temp->left)
        {
            temp->left = new node;
            temp->left->data = data;
            temp->left->left = temp->left->right = NULL;
            return root;
        }
        else
            q.push(temp->left);

        if (!temp->right)
        {
            temp->right = new node;
            temp->right->data = data;
            temp->right->left = temp->right->right = NULL;
            return root;
        }
        else
            q.push(temp->right);
    }

    return root;
}

void bfs(node *head)
{
    queue<node *> q;
    q.push(head);

    while (!q.empty())
    {
        int qSize = q.size();

        #pragma omp parallel for
        for (int i = 0; i < qSize; i++)
        {
            node *curr;

            #pragma omp critical
            {
                curr = q.front();
                q.pop();
                cout << curr->data << " ";
            }

            #pragma omp critical
            {
                if (curr->left)
                    q.push(curr->left);

                if (curr->right)
                    q.push(curr->right);
            }
        }
    }
}

void dfs(node *head)
{
    if (head == NULL)
        return;

    cout << head->data << " ";

    #pragma omp parallel sections
    {
        #pragma omp section
        dfs(head->left);

        #pragma omp section
        dfs(head->right);
    }
}

int main()
{
    node *root = NULL;

    root = insert(root, 1);
    insert(root, 2);
    insert(root, 3);
    insert(root, 4);
    insert(root, 5);
    insert(root, 6);
    insert(root, 7);

    cout << "BFS:\n";
    bfs(root);

    cout << "\nDFS:\n";
    dfs(root);

    return 0;
}