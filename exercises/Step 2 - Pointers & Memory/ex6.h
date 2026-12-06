//
// Created by Guillaume on 2026-12-02.
//

#ifndef CSTORE_EX6_H
#define CSTORE_EX6_H

struct node
{
    int value;
    struct node *next;
};

int list_push_front(struct node **head, int value);

struct node *list_find(const struct node *head, int value);

int list_remove_value(struct node **head, int value);

void list_free(struct node **head);

#endif //CSTORE_EX6_H
