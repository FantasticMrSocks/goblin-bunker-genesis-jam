#include "res_gfx.h"
#include <genesis.h>
#include <tools.h>
#include <maths.h>
#include "demon.h"

int num_demons = 0;
struct Demon list_of_demons[100];

struct Demon spawn_demon() {
    struct Demon demon;
    if ((random() % 2) < 1) {
        demon.pos_x = random() % 320;
        demon.pos_y = 224 * (random() % 2);
    } else {
        demon.pos_x = 320 * (random() % 2);
        demon.pos_y = random() % 224;
    }
    demon.spr = SPR_addSprite(&spr_donut, demon.pos_x, demon.pos_y, TILE_ATTR_FULL(PAL1, TRUE, FALSE, FALSE, 0));
    // disable auto tile upload (all tiles are already loaded in VRAM)
    SPR_setAutoTileUpload(demon.spr, FALSE);
    list_of_demons[num_demons] = demon;
    num_demons++;
    return demon;
}

void update_demon(struct Demon *demon, int target_x, int target_y) {
    int x = (*demon).pos_x;
    int y = (*demon).pos_y;

    if (x < target_x) {
        (*demon).pos_x += 1;
    } else if (x > target_x) {
        (*demon).pos_x -= 1;
    }

    if (y < target_y) {
        (*demon).pos_y += 1;
    } else if (y > target_y) {
        (*demon).pos_y -= 1;
    }
    SPR_setPosition((*demon).spr, x, y);
}