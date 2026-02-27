#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int value;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
    Node* tail;
    int size;
} LinkedList;

LinkedList* create_list(){
    LinkedList* list = malloc(sizeof(LinkedList));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void destroy_list(LinkedList* list){
    Node* tmp;
    Node* current = list->head;
    while (current != NULL) {
        tmp = current->next;
        free(current);
        current = tmp;
    }
    free(list);
}

void add_node(LinkedList* list, int value){
    Node* new_node = malloc(sizeof(Node));
    new_node->value = value;
    new_node->next = NULL;
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
}

void add_node_at_the_beginning(LinkedList* list, int value){
    Node* new_head = malloc(sizeof(Node));
    new_head->value = value;
    new_head->next = list->head;
    list->head = new_head;
    if (list->tail == NULL) {
        list->tail = new_head;
    }
    list->size++;
}

void remove_node(LinkedList* list){
    if (list->head == NULL) {
        return;
    }
    if (list->head == list->tail) {
        free(list->head);
        list->head = NULL;
        list->tail = NULL;
    } else {
       Node* tmp = list->head;
       while (tmp->next != list->tail) {
           tmp = tmp->next;
       }
       free(list->tail);
       tmp->next = NULL;
       list->tail = tmp;
    }
    list->size--;
}

void remove_head(LinkedList* list){
    Node* head = list->head;
    if (head == NULL){
        return;
    }
    Node* new_head = list->head->next;
    list->head = new_head;
    if (list->head == NULL) {
        list->tail = NULL;
    }
    head->next = NULL;
    list->size--;
    free(head);
}

void remove_element(LinkedList* list, int value){
    if (list->head == NULL) {
        return;
    }
    if (list->head->value == value) {
        remove_head(list);
        return;
    }
    Node* tmp = list->head->next;
    Node* prev = list->head;
    while (tmp != NULL && tmp->value != value) {
        prev = tmp;
        tmp = tmp->next;
    }

    if (tmp != NULL) {
        prev->next = tmp->next;
        if (list->tail == tmp) {
            list->tail = prev;
        }
        list->size--;
        free(tmp);
    }

}

int find_element(LinkedList* list, int value){
    Node* tmp = list->head;
    while (tmp != NULL) {
        if (tmp->value == value) {
            return 1;
        }
        tmp = tmp->next;
    }
    return 0;
}

int get_size(LinkedList* list){
    return list->size;
}

void print_list(LinkedList* list){
    Node* tmp = list->head;
    while (tmp != NULL) {
        printf("%d\n", tmp->value);
        tmp = tmp->next;
    }
}

int main(){
    LinkedList* list = create_list();
    add_node(list, 3);
    add_node(list, 5);
    add_node(list, 7);
    add_node(list, 9);
    int size = get_size(list);
    printf("%d\n", size);
    printf("%s\n", "====================================");
    print_list(list);
    remove_element(list, 7);
    printf("%s\n", "====================================");
    print_list(list);
    int res = find_element(list, 5);
    printf("%s\n", "====================================");
    if (res == 1) {
        printf("%s\n", "FOUND!");
    } else {
        printf("%s\n", "NOT FOUND!");
    }
    remove_node(list);
    print_list(list);
    printf("%s\n", "====================================");
    size = get_size(list);
    printf("%d\n", size);
    add_node(list, 6);
    remove_head(list);
    printf("%s\n", "====================================");
    print_list(list);
    destroy_list(list);
    return 0;
}
