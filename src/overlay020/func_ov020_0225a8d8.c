#include "game/oam_manager.h"
#include "game/ov020_board.h"
#include "game/ov020_duel_info.h"
#include "game/sprite_cell.h"

typedef struct {
    Ov020BoardCard top, second;
    Ov020BoardLocation location;
    short count;
} Ov020PileViewView;

typedef struct {
    int x, y;
} Ov020Point;

extern OamManager gOv020_BoardOamManager;
extern void func_ov020_02258cc0(Ov020BoardCard *card);
extern Ov020Point Ov020_GetPileBasePosition(int player, int area);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);

void func_ov020_0225a8d8(Ov020PileViewView *pile) {
    Ov020Point position;
    Sprite icon;
    Ov020Point result;
    int height, x, y;

    if (pile->count == 0) {
        return;
    }
    func_ov020_02258cc0(&pile->top);
    if (Ov020_GetCardAnimationBusyValue(&pile->top) != 0 ||
            Ov020_GetCardAnimationBusyValue(&pile->second) != 0) {
        func_ov020_02258cc0(&pile->second);
    }
    height = pile->count / 10;
    if (height > 3) {
        height = 3;
    }
    if (height == 0) {
        return;
    }
    result = Ov020_GetPileBasePosition(pile->location.player, pile->location.area);
    position = result;
    x = pile->location.area == 12;
    x ^= pile->location.player == (gOv020_DuelInfo.localPlayer ^ 1);
    height = height - 1 + x * 3;
    y = position.y - 16;
    x = position.x - 16;
    icon.attr01 = ((x & 0x1ff) << 16) | ((y & 0xff) | 0x80000000);
    icon.attr2 = ((height << 9) + 0x800) / 128 | 0x2800;
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &icon, 1);
}
