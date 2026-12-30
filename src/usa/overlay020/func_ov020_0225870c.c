#include "nnsys/g2d.h"
#include "game/oam_manager.h"
#include "../game/ov020_board.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_position.h"
#include "../game/sprite_cell.h"

extern OamManager gOv020_BoardOamManager;
extern void func_ov020_02256af4(Ov020BoardCard *card);

void func_ov020_0225870c(Ov020PileView *pile) {
    int height, x, y;

    if (pile->count == 0) {
        return;
    }
    func_ov020_02256af4(&pile->top);
    if (Ov020_GetCardAnimationBusyValue(&pile->top) != 0 ||
            Ov020_GetCardAnimationBusyValue(&pile->second) != 0) {
        func_ov020_02256af4(&pile->second);
    }
    height = pile->count / 10;
    if (height > 3) {
        height = 3;
    }
    if (height == 0) {
        return;
    }
    Ov020Point position = Ov020_GetPileBasePosition(pile->location.player, pile->location.area);
    Sprite icon;
    x = pile->location.area == 12;
    x ^= pile->location.player == (gOv020_DuelInfo.localPlayer ^ 1);
    height = height - 1 + x * 3;
    y = position.y - 16;
    x = position.x - 16;
    icon.attr01 = ((x & 0x1ff) << 16) | ((y & 0xff) | 0x80000000);
    icon.attr2 = ((height << 9) + 0x800) / 128 | 0x2800;
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &icon, 1);
}
