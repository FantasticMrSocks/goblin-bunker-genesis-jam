// base SGDK include
#include <genesis.h>
#include <tools.h>
#include <string.h>

// file header (not really useful here but just for the example)
#include "main.h"

// include our own resources
#include "res_gfx.h"
#include "res_snd.h"

// include our own code
#include "demon.h"

#define TABLE_LEN       220
#define MAX_DONUT       40
#define MAX_DONUT_ANIM  8
#define MAX_DEMON       10000

// forward declarations
static u16 loadStarField(u16 vramIndex);
static u16 loadSprites(u16 vramIndex);
static void animateStarfield(void);

static void joyEvent(u16 joy, u16 changed, u16 state);

// scrolling tables
s16 scroll_PLAN_B[TABLE_LEN];
fix16 scroll_PLAN_B_F[TABLE_LEN];
fix16 scroll_speed[TABLE_LEN];

// donut sprites
Sprite* demons[MAX_DEMON];
u16 animVramIndexes[MAX_DONUT_ANIM];

// donut animation variables
fix16 donutPhase;
fix16 donutPhaseSpeed;
fix16 donutAmplitude;
s16 donutAngleStep;
fix16 donutAmplitudeStep;

// player info
struct Actor {
    int pos_x;
    int pos_y;
    int width;
    int height;
    Sprite* spr;
};

struct Actor player;

int main(bool hardReset)
{
    // disable interrupt when accessing VDP
    SYS_disableInts();

    VDP_setTextPalette(PAL2);

    u16 vramIndex = TILE_USER_INDEX;

    // load starfield image and donut sprite
    vramIndex = loadStarField(vramIndex);
    vramIndex = loadSprites(vramIndex);

    // re enable interrupts
    SYS_enableInts();

    // set up the joy handler
    JOY_setEventHandler(&joyEvent);

    XGM_startPlay(mus_actraiser);

    donutPhase = FIX16(0);
    donutPhaseSpeed = FIX16(2);
    donutAmplitude = FIX16(50);

    donutAngleStep = (360 * 2) / MAX_DONUT;
    donutAmplitudeStep = FIX16(3);

    player.pos_x = 0;
    player.pos_y = 0;
    player.spr = SPR_addSprite(&spr_donut, 0, 0, TILE_ATTR_FULL(PAL1, TRUE, FALSE, FALSE, 0));

    //  Start !!!!
    while (TRUE)
    {
        random();
        // read joypad 1
        u16 button = JOY_readJoypad(JOY_1);
        if (button) random();

        //move player
        if (button & BUTTON_LEFT) player.pos_x -= 2;
        if (button & BUTTON_RIGHT) player.pos_x += 2;
        if (button & BUTTON_UP) player.pos_y -= 2;
        if (button & BUTTON_DOWN) player.pos_y += 2;

        animateStarfield();

        for (int i = 0; i < num_demons; i++) update_demon(&list_of_demons[i], player.pos_x, player.pos_y);

        VDP_showCPULoad(0, 0);
        
        VDP_clearTextLine(1);
        char demon_debug[100];
        sprintf(demon_debug,"The number of demons is %d", num_demons);
        VDP_drawText(demon_debug, 0, 1);

        VDP_clearTextLine(2);
        char player_debug[100];
        sprintf(player_debug, "Player position: [%d,%d]", player.pos_x, player.pos_y);
        VDP_drawText(player_debug, 0, 2);

        VDP_clearTextLine(3);
        char last_demon_debug[100];
        sprintf(last_demon_debug, "Last demon position: [%d,%d]", list_of_demons[num_demons-1].pos_x, list_of_demons[num_demons-1].pos_y);
        VDP_drawText(last_demon_debug, 0, 3);

        // update sprites
        SPR_update();
        SPR_setPosition(player.spr, player.pos_x, player.pos_y);
        
        // wait for the end of frame and do all the vblank process
        SYS_doVBlankProcess();
    }

    return 0;
}

static u16 loadStarField(u16 vramIndex)
{
    // Draw the foreground
    VDP_drawImageEx(BG_B, &img_starfield, TILE_ATTR_FULL(PAL1, FALSE, FALSE, FALSE, vramIndex), 0, 0, TRUE, FALSE);
    vramIndex += img_starfield.tileset->numTile;

    // Set the proper scrolling mode (line by line)
    VDP_setScrollingMode(HSCROLL_LINE, VSCROLL_PLANE);

    // Create the scrolling offset table
    s16 s = 1;
    for(s16 i = 0; i < TABLE_LEN; i++)
    {
        s16 ns;

        scroll_PLAN_B_F[i] = FIX16(0);
        do
        {
            ns = -((random() & 0x7F) + 10);
        }
        while (ns == s);
        scroll_speed[i] = ns;
        s = ns;
    }

    return vramIndex;
}

static u16 loadSprites(u16 vramIndex)
{
    // load tilesets
    Animation* anim = spr_donut.animations[0];
    for(s16 i = 0; i < anim->numFrame; i++)
    {
        TileSet* tileset = anim->frames[i]->tileset;
        VDP_loadTileSet(tileset, vramIndex, TRUE);
        animVramIndexes[i] = vramIndex;
        vramIndex += tileset->numTile;
    }

    // init the sprite engine
    SPR_init();

    // load sprite palette
    PAL_setPalette(PAL2, spr_donut.palette->data, CPU);
    // first update
    SPR_update();

    return vramIndex;
}

static void animateStarfield()
{
    for(s16 i = 0; i < TABLE_LEN; i++)
    {
        scroll_PLAN_B_F[i] += scroll_speed[i];
        scroll_PLAN_B[i] = F16_toInt(scroll_PLAN_B_F[i]);
    }

    // send hscroll table to VDP using DMA queue (will be done on vblank by SYS_doVBlankProcess())
   VDP_setHorizontalScrollLine(BG_B, 2, scroll_PLAN_B, TABLE_LEN, DMA_QUEUE);
}

static void joyEvent(u16 joy, u16 changed, u16 state)
{
    if (joy == JOY_1)
    {
        if (changed & state & BUTTON_A) spawn_demon();
    }
}
