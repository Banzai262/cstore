//
// Created by Guillaume on 2026-12-02.
//

#include "ex6.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int list_push_front(struct node** head, int value)
{
    struct node* newnode = malloc(sizeof(struct node));
    if (newnode == NULL)
    {
        return -1;
    }

    newnode->value = value;
    newnode->next = *head;
    *head = newnode;

    return 0;
}

struct node* list_find(const struct node* head, int value)
{
    if (!head)
    {
        return NULL;
    }

    struct node* current = head;

    while (current)
    {
        if (current->value == value)
        {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

int list_remove_value(struct node** head, int value)
{
    assert(head != NULL);

    if (*head == NULL)
    {
        return 0;
    }

    struct node* current = *head;

    while (current->next != NULL)
    {
        if (current->next->value == value)
        {
            struct node* temp = current->next;
            current->next = current->next->next;
            free(temp);
            return 1;
        }
        current = current->next;
    }

    if ((*head)->value == value)
    {
        struct node *old = *head;
        *head = old->next;
        free(old);
        return 1;
    }

    return 0;
}

void list_free(struct node** head)
{
    struct node* current = *head;
    struct node* tmp;

    while (current)
    {
        tmp = current->next;
        current->next = NULL;
        free(current);
        current = tmp;
    }
    *head = NULL;
}

int main(void)
{
    printf("Hello ex 6! ====================\n");

    struct node* head = NULL;
    list_free(&head);

    list_push_front(&head, 1);
    list_push_front(&head, 2);
    list_push_front(&head, 3);

    list_free(&head);
    assert(head == NULL);

    list_push_front(&head, 1);
    list_push_front(&head, 2);
    list_push_front(&head, 3);
    list_push_front(&head, 4);

    struct node *temp = head;

    while (temp != NULL){
        printf("%d -> ", temp->value);
        temp = temp->next;
    }
    printf("\n");

    assert(head->value == 4);
    assert(head->next->value == 3);
    assert(head->next->next->value == 2);
    assert(head->next->next->next->value == 1);

    struct node *result2 = list_find(head, 2);
    struct node *result4 = list_find(head, 5);
    assert(result2->value == 2);
    assert(result4 == NULL);

    int result_missing = list_remove_value(&head, 100);
    assert(result_missing == 0);
    int result_middle = list_remove_value(&head, 2);
    assert(result_middle == 1);
    int result_tail = list_remove_value(&head, 1);
    assert(result_tail == 1);
    int result_head = list_remove_value(&head, 4);
    assert(result_head == 1);
    int result_single = list_remove_value(&head, 3);
    assert(result_single == 1);
    int result_empty = list_remove_value(&head, 2);
    assert(result_empty == 0);
    assert(head == NULL);

    list_free(&head);

    return 0;
}
