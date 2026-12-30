#include "game/ov020_duel_info.h"
#include "game/ov020_oam.h"
#include "game/ov020_player.h"
#include "game/shared_scene.h"

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    int x;
    int y;
} Ov020Point;

typedef struct {
    char pad0[0x590];
    u16 player : 1;
    u16 area : 5;
} Ov020Board;

extern int func_ov020_021bfd34(int player, int slot, int otherPlayer, int otherSlot);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int func_ov020_021bfc48(int player, int slot, int index);
extern int func_ov020_021c7000(int player, int slot, int otherPlayer, int otherSlot);
extern void func_ov020_02268c9c(Ov020Point *out, void *board, int player, int area, int index);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);

static inline void getPoint(Ov020Point *result, Ov020Board *board, int player, int area, int index) {
    Ov020Point point;

    func_ov020_02268c9c(&point, board, player, area, index);
    *result = point;
}

static inline int placeSprite(int x, int y, int shape) {
    return (y & 0xff) | shape | ((x & 0x1ff) << 16);
}

void func_ov020_022660c4(Ov020Board *board) {
    int player;
    int slot;
    int relation;

    if (board->area > 10) {
        return;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            relation = 0;
            if (gSharedState.frame & 8) {
                if (func_ov020_021bfd34(player, slot, board->player, board->area)) {
                    relation = 6;
                }
            }
            if (Ov020_GetSlot(player, slot)->card.id != 0) {
                if (relation == 0 && board->player == player && board->area == slot) {
                    if (Ov020_IsCardProhibited(Ov020_GetSlot(player, slot)->card.id,
                            Ov020_GetSlot(player, slot)->card.player +
                            Ov020_GetSlot(player, slot)->card.index * 2)) {
                        relation = 7;
                    } else if (Ov020_GetSlot(player, slot)->faceUp != 0) {
                        if ((Ov020_GetSlot(player, slot)->flags >> 5) & 1) {
                            relation = 7;
                        }
                    } else if (player == gOv020_DuelInfo.localPlayer) {
                        if (func_ov020_021bfc48(player, slot, 0)) {
                            relation = 7;
                        }
                    }
                }
                if (relation == 0) {
                    relation = func_ov020_021c7000(player, slot, board->player, board->area);
                }
                if (relation == 0) {
                    relation = func_ov020_021c7000(board->player, board->area, player, slot);
                }
            }
            if (relation != 0) {
                Ov020Point position;
                Sprite sprite;
                int tile;

                getPoint(&position, board, player, slot, 0);
                tile = (relation - 1) * 0x100 + 0x8600;
                sprite.attr = placeSprite(position.x - 8, position.y - 8, 0x40002000);
                sprite.tile = (tile / 128) | 0x1400;
                NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
            }
        }
    }
}
