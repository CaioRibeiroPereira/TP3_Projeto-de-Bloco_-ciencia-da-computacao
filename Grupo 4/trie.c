#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <arpa/inet.h>

// ESTRUTURA 
typedef struct Node {
    struct Node *left;
    struct Node *right;
    int route_id; // -1 = não terminal
} Node;

//CRIAR NÓ 
Node* create_node() {
    Node* n = malloc(sizeof(Node));
    n->left = n->right = NULL;
    n->route_id = -1;
    return n;
}

// INSERÇÃO 
void insert(Node* root, uint32_t ip, int prefix, int route_id) {
    Node* curr = root;

    for (int i = 0; i < prefix; i++) {
        int bit = (ip >> (31 - i)) & 1;

        if (bit == 0) {
            if (!curr->left) curr->left = create_node();
            curr = curr->left;
        } else {
            if (!curr->right) curr->right = create_node();
            curr = curr->right;
        }
    }

    curr->route_id = route_id;
}

// BUSCA (LPM)
int lookup(Node* root, uint32_t ip) {
    Node* curr = root;
    int last = -1;

    for (int i = 0; i < 32; i++) {
        if (curr->route_id != -1)
            last = curr->route_id;

        int bit = (ip >> (31 - i)) & 1;

        if (bit == 0) {
            if (!curr->left) break;
            curr = curr->left;
        } else {
            if (!curr->right) break;
            curr = curr->right;
        }
    }

    return last;
}

// MAIN
int main() {

    Node* root = create_node();

    // Inserções
    insert(root, inet_addr("192.168.0.0"), 16, 10);
    insert(root, inet_addr("192.168.1.0"), 24, 20);
    insert(root, inet_addr("192.168.1.128"), 25, 30);
    insert(root, inet_addr("10.0.0.0"), 8, 40);
    insert(root, inet_addr("0.0.0.0"), 0, 50);

    // Testes
    printf("192.168.0.50 -> %d\n", lookup(root, inet_addr("192.168.0.50")));
    printf("192.168.1.20 -> %d\n", lookup(root, inet_addr("192.168.1.20")));
    printf("192.168.1.150 -> %d\n", lookup(root, inet_addr("192.168.1.150")));
    printf("10.255.0.1 -> %d\n", lookup(root, inet_addr("10.255.0.1")));
    printf("8.8.8.8 -> %d\n", lookup(root, inet_addr("8.8.8.8")));

    return 0;
}