#include "game/oam_manager.h"
#include "game/ov020_shared.h"
#include "game/sprite_cell.h"

extern OamManager gOv020_BoardOamManager;
extern int func_ov020_021c3a58(int player, int slot);
extern void func_ov020_02268c9c(Ov020_02268c9c *out, void *board, int player, int area, int index);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);

void func_ov020_02266eb0(void *board) {
    Sprite sprite;
    Ov020_02268c9c pos;
    Ov020_02268c9c out;
    int player;
    int slot;

    sprite.attr01 = 0x80000000;
    sprite.attr2 = 0x4d1a;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 10; slot++) {
            if (func_ov020_021c3a58(player, slot) == 0) {
                func_ov020_02268c9c(&out, board, player, slot, 0);
                pos = out;
                sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | ((pos.y - 0x10) & 0xff) |
                        (((pos.x - 0x10) & 0x1ff) << 16);
                NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
            }
        }
    }
}
