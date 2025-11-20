#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

list_t* list_alloc() {
    list_t* list = malloc(sizeof(list_t));
    list->head = NULL;
    return list;
}

void list_free(list_t* list) {
    node_t* current = list->head;
    node_t* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

void list_add_to_front(list_t* list, int value) {
    node_t* newNode = malloc(sizeof(node_t));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
}

void list_add_to_back(list_t* list, int value) {
    node_t* newNode = malloc(sizeof(node_t));
    newNode->value = value;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
        return;
    }

    node_t* curr = list->head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = newNode;
}

void list_add_at_index(list_t* list, int index, int value) {
    if (index == 0) {
        list_add_to_front(list, value);
        return;
    }

    node_t* curr = list->head;
    for (int i = 0; curr != NULL && i < index - 1; i++) {
        curr = curr->next;
    }

    if (curr == NULL) return;

    node_t* newNode = malloc(sizeof(node_t));
    newNode->value = value;
    newNode->next = curr->next;
    curr->next = newNode;
}

int list_remove_from_front(list_t* list) {
    if (list->head == NULL) return -1;

    node_t* temp = list->head;
    int val = temp->value;

    list->head = list->head->next;
    free(temp);

    return val;
}

int list_remove_from_back(list_t* list) {
    if (list->head == NULL) return -1;

    if (list->head->next == NULL) {
        int val = list->head->value;
        free(list->head);
        list->head = NULL;
        return val;
    }

    node_t* curr = list->head;

    while (curr->next->next != NULL) {
        curr = curr->next;
    }

    int val = curr->next->value;
    free(curr->next);
    curr->next = NULL;

    return val;
}

int list_remove_at_index(list_t* list, int index) {
    if (index == 0) {
        return list_remove_from_front(list);
    }

    node_t* curr = list->head;

    for (int i = 0; curr != NULL && i < index - 1; i++) {
        curr = curr->next;
    }

    if (curr == NULL || curr->next == NULL) return -1;

    node_t* temp = curr->next;
    int val = temp->value;

    curr->next = temp->next;
    free(temp);

    return val;
}

int list_get_elem_at(list_t* list, int index) {
    node_t* curr = list->head;

    for (int i = 0; curr != NULL && i < index; i++) {
        curr = curr->next;
    }

    if (curr == NULL) return -1;
    return curr->value;
}

int list_length(list_t* list) {
    int count = 0;
    node_t* curr = list->head;

    while (curr != NULL) {
        count++;
        curr = curr->next;
    }
    return count;
}

char* listToString(list_t* list) {
    static char buffer[1024];
    buffer[0] = '\0';

    node_t* curr = list->head;

    while (curr != NULL) {
        char temp[32];
        sprintf(temp, "%d->", curr->value);
        strcat(buffer, temp);
        curr = curr->next;
    }

    strcat(buffer, "NULL");
    return buffer;
}
