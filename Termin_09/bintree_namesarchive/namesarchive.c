#include "namesarchive.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct node {
    char *name;
    struct node* left;
    struct node* right;
} node_t;

static node_t* root = NULL;

static node_t* createNode(const char* name)
{
    node_t* newNode = (node_t*) calloc(1, sizeof(node_t));
    if(!newNode)
        return NULL;

    char *nameCpy = (char*) calloc(strlen(name)+1, sizeof(char));
    if(!nameCpy){
        free(newNode);
        return NULL;
    }

    strncpy(nameCpy, name, strlen(name));
    newNode->name = nameCpy;
    return newNode;
}

static node_t* insertNode(node_t* root, node_t* newNode)
{
    if(!root) {
        return newNode;
    }

    if(strcmp(newNode->name, root->name) < 0)
        root->left = insertNode(root->left, newNode);
    else if(strcmp(newNode->name, root->name) > 0)
        root->right = insertNode(root->right, newNode);
    
    return root;
}

// Fügt einen Namen hinzu. Im Fehlerfall (kein Speicher mehr) soll 0, ansonsten 1 zurückgegeben werden.
// Der Name soll in beliebiger Länge gespeichert werden können.
int addName(const char *name)
{
    node_t* newNode = createNode(name);
    if(!newNode)
        return 0;

    root = insertNode(root, newNode);
    return 1;
}

static node_t* findMinimum(node_t* root)
{
    if(root && root->left)
        return findMinimum(root->left);
    return root;
}

static void freeNode(node_t* root)
{
    if(root) {
        free(root->name);
        free(root);
    }
}

static node_t* deleteNode(node_t* root, const char *name, int *success)
{
    if(!root) 
        return NULL;

    if(strcmp(name, root->name) < 0)
        root->left = deleteNode(root->left, name, success);
    else if(strcmp(name, root->name) > 0)
        root->right = deleteNode(root->right, name, success);
    else {
        *success = 1;
        // 1 Kind
        if(!root->right) {
            node_t* tmp = root->left;
            freeNode(root);
            return tmp;
        }
        else if(!root->left) {
            node_t* tmp = root->right;
            freeNode(root);
            return tmp;
        }
        // 2 Kinder
        else {
            node_t* successor = findMinimum(root->right);
            char *rootName = root->name;
            root->name = successor->name;
            successor->name = rootName;
            root->right = deleteNode(root->right, rootName, success);
        }
    }

    return root;
}

// Entfernt den angegebenen Namen. Gibt bei Erfolg 1 zurück, ansonsten 0 (Name konnte nicht gefunden werden).
int removeName(const char *name)
{
    int success = 0;
    deleteNode(root, name, &success);
    return success;
}

void inorder(node_t *root)
{
    if(root) {
        inorder(root->left);
        printf("%s\n", root->name);
        inorder(root->right);
    }
}

// Gibt die Namen zeilenweise und alphabetisch sortiert aus.
void printNamesSorted()
{
    inorder(root);
}


void destroyTree(node_t* root)
{
    if(root) {
        destroyTree(root->left);
        destroyTree(root->right);
        free(root->name);
        free(root);
    }
}

// Leert das Archiv
void clearArchive()
{
    destroyTree(root);
    root = NULL;
}