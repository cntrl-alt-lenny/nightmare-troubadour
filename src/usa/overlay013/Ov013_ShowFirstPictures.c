#include "../game/scene2d.h"
#include <nitro/gx.h>
#include "../game/ov000_core.h"

typedef struct {
    u32 state : 8;                  /* LOGOS_ */
    u32 timer : 8;                  /* frames since the pair of pictures began */
    u32 pair : 8, : 8;
} Logos;
extern Logos gOv013_Logos;

#pragma explicit_zero_data on       /* the original has it in .data, not in .bss */
#pragma explicit_zero_data off

void Ov013_LoadPictures(int pair);

/* Second step: loads the first pair and turns both screens on. */
int Ov013_ShowFirstPictures(void) {
    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1);
    Ov013_LoadPictures(gOv013_Logos.pair);
    Ov000_ShowPlanes(0, PLANE_BG0);
    Ov000_ShowPlanes(1, PLANE_BG0);
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_OBJ, 2);
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    return 1;
}
