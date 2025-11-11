#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10  // You can adjust the size as needed

// Node structure for linked list (used for separate chaining)
typedef struct Node {
    char* key;
    int value;
    struct Node* next;
} Node;

// Hash table structure
typedef struct HashTable {
    Node* buckets[TABLE_SIZE];
} HashTable;

// Simple hash function for strings
unsigned int hash(const char* key) {
    unsigned int hash = 0;
    while (*key) {
        hash = (hash * 31) + *key++;  // 31 is a prime number
    }
    return hash % TABLE_SIZE;
}

// Create a new hash table
HashTable* create_table() {
    HashTable* table = malloc(sizeof(HashTable));
    for (int i = 0; i < TABLE_SIZE; i++) {
        table->buckets[i] = NULL;
    }
    return table;
}

// Create a new node
Node* create_node(const char* key, int value) {
    Node* node = malloc(sizeof(Node));
    node->key = strdup(key);  // duplicate the string
    node->value = value;
    node->next = NULL;
    return node;
}

// Insert key-value pair into hash table
void insert(HashTable* table, const char* key, int value) {
    unsigned int index = hash(key);
    Node* newNode = create_node(key, value);

    if (table->buckets[index] == NULL) {
        table->buckets[index] = newNode;
    } else {
        Node* current = table->buckets[index];
        while (current->next != NULL && strcmp(current->key, key) != 0) {
            current = current->next;
        }
        if (strcmp(current->key, key) == 0) {
            // Update existing key
            current->value = value;
            free(newNode->key);
            free(newNode);
        } else {
            current->next = newNode;
        }
    }
}

// Search for a key in the hash table
int search(HashTable* table, const char* key) {
    unsigned int index = hash(key);
    Node* current = table->buckets[index];
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }
    return -1;  // not found
}

// Delete a key from the hash table
void delete(HashTable* table, const char* key) {
    unsigned int index = hash(key);
    Node* current = table->buckets[index];
    Node* prev = NULL;

    while (current != NULL && strcmp(current->key, key) != 0) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) return;  // key not found

    if (prev == NULL)
        table->buckets[index] = current->next;
    else
        prev->next = current->next;

    free(current->key);
    free(current);
}

// Free the entire table
void free_table(HashTable* table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node* current = table->buckets[i];
        while (current) {
            Node* temp = current;
            current = current->next;
            free(temp->key);
            free(temp);
        }
    }
    free(table);
}

// Example usage
int main() {
    HashTable* table = create_table();

    insert(table, "apple", 3);
    insert(table, "banana", 5);
    insert(table, "grape", 7);

    printf("apple => %d\n", search(table, "apple"));
    printf("banana => %d\n", search(table, "banana"));
    printf("grape => %d\n", search(table, "grape"));

    delete(table, "banana");
    printf("banana (after delete) => %d\n", search(table, "banana"));

    free_table(table);
    return 0;
}
