#ifndef __DEMON__
#define __DEMON__

struct Demon {
    int pos_x;
    int pos_y;
    Sprite* spr;
};

extern struct Demon list_of_demons[100];
extern int num_demons;

struct Demon spawn_demon();

void update_demon(struct Demon*, int, int);

#endif