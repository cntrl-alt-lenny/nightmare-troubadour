#include "nnsys/g2d.h"
#include "../game/ov020_position.h"
#include "../game/ov020_board.h"
#include "game/oam_manager.h"
#include "../game/ov020_shared.h"
#include "../game/sprite_cell.h"

extern OamManager gOv020_BoardOamManager;
extern int Ov020_IsZoneUsable(int player, int slot);

void func_ov020_02264b44(void *board) {
    Sprite sprite;
    Ov020Point pos;
    Ov020Point out;
    int player;
    int slot;

    sprite.attr01 = 0x80000000;
    sprite.attr2 = 0x4d1a;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 10; slot++) {
            if (Ov020_IsZoneUsable(player, slot) == 0) {
                out = func_ov020_02266930(board, player, slot, 0);
                pos = out;
                sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | ((pos.y - 0x10) & 0xff) |
                        (((pos.x - 0x10) & 0x1ff) << 16);
                NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
            }
        }
    }
}
