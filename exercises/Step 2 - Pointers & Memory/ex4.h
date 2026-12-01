//
// Created by Guillaume on 2026-11-29.
//

#ifndef CSTORE_EX4_H
#define CSTORE_EX4_H

struct point {
    int x, y;
};

struct point *point_create(int x, int y);

void point_destroy(struct point *p);

void point_translate(struct point *p, int dx, int dy);

#endif //CSTORE_EX4_H
