#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Node {
	char* text;
	struct Node* prev;
	struct Node* next;
} Node;

typedef struct {
	Node* head;
	Node* tail;
} List;

void insert(List* list, const char* text) {
	// malloc() - A function in C that dynamically allocates 
	// a specified number of bytes in memory
	Node* node = malloc(sizeof(Node)); 
	if (node == NULL) return;

	node->text = malloc(strlen(text) + 1);
	if (node->text == NULL) return;
	strcpy(node->text, text);

	node->prev = list->tail;
	node->next = NULL;

	if (list->tail != NULL) {
		list->tail->next = node;
	}
	else {
		list->head = node;
	}

	list->tail = node;
}

Node* find(List* list, const char* text) {
	Node* cur = list->head;
	while (cur != NULL) {
		if (strcmp(cur->text, text) == 0) {
			return cur;
		}
		cur = cur->next;
	}
	return NULL;
}

bool delete(List* list, const char* text) {
	Node* node = find(list, text);
	if (node == NULL) return false;

	if (node->prev != NULL) {
		node->prev->next = node->next;
	}
	else {
		list->head = node->next;
	}

	if (node->next != NULL) {
		node->next->prev = node->prev;
	}
	else {
		list->tail = node->prev;
	}

	// free() - A function in that is used to free/deallocate the dynamically allocated memory
	// helps in reducing memory wastage.
	free(node->text);
	free(node);
	return true;
}

int main(void) {
	printf("Hello, World!\n");

	List list;
	list.head = NULL;
	list.tail = NULL;

	insert(&list, "apple");
	insert(&list, "banana");
	insert(&list, "cherry");

	Node* foundNode = find(&list, "banana");
	printf("find banana: %s\n", foundNode ? "FOUND" : "NOT FOUND");

	delete(&list, "banana");
	delete(&list, "apple");
	delete(&list, "cherry");

	return 0;
}