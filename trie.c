#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Trie {
    struct Trie* children[26];
    bool isEnd;
} Trie;

Trie* createNode() {
    Trie* node = (Trie*)malloc(sizeof(Trie));
    node->isEnd = false;
    for (int i = 0; i < 26; i++)
        node->children[i] = NULL;
    return node;
}

void insert(Trie* root, char* word) {
    Trie* temp = root;
    for (int i = 0; word[i]; i++) {
        int idx = word[i] - 'a';
        if (!temp->children[idx])
            temp->children[idx] = createNode();
        temp = temp->children[idx];
    }
    temp->isEnd = true;
}

bool search(Trie* root, char* word) {
    Trie* temp = root;
    for (int i = 0; word[i]; i++) {
        int idx = word[i] - 'a';
        if (!temp->children[idx]) return false;
        temp = temp->children[idx];
    }
    return temp->isEnd;
}

bool startsWith(Trie* root, char* prefix) {
    Trie* temp = root;
    for (int i = 0; prefix[i]; i++) {
        int idx = prefix[i] - 'a';
        if (!temp->children[idx]) return false;
        temp = temp->children[idx];
    }
    return true;
}

int main() {
    Trie* trie = createNode();

    insert(trie, "apple");
    printf("%d\n", search(trie, "apple")); // 1
    printf("%d\n", search(trie, "app"));   // 0
    printf("%d\n", startsWith(trie, "app")); // 1

    insert(trie, "app");
    printf("%d\n", search(trie, "app")); // 1

    return 0;
}
