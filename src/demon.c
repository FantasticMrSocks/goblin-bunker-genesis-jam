#include "demon.h"
#include "res_gfx.h"
#include <genesis.h>
#include <tools.h>
#include <maths.h>

struct Demon {
    int pos_x;
    int pos_y;
    Sprite* spr;
};

struct Demon spawn_demon() {
    struct Demon demon;
    if ((random() % 2) < 1) {
        demon.pos_x = random() & 320;
        demon.pos_y = 224 * (random() & 2);
    } else {
        demon.pos_x = 320 * (random() & 2);
        demon.pos_y = random() & 224;
    }
    demon.spr = SPR_addSprite(&spr_donut, 0, 0, TILE_ATTR_FULL(PAL2, TRUE, FALSE, FALSE, 0));
    return demon;
}

void update_demon(struct Demon demon, int target_x, int target_y) {

}