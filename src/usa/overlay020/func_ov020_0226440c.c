#include "../game/ov020_markers.h"
#include "../game/sprite_cell.h"
#include "../game/ov020_view.h"
#include "nnsys/g2d.h"
#include "../game/ov020_position.h"
#include "../game/ov020_board.h"
#include "game/types.h"
#include "../game/angle_tables.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_oam.h"

extern unsigned int Touch_IsHeld(void);
extern void Touch_GetPoint(int *x, int *y);
extern u16 FX_Atan2Idx(int x, int y);
extern void MTX_Rot22_(int *matrix, int a, int b);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern int Ov020_GetCardAnimationBusyValue(Ov020BoardCard *card);
extern int func_ov020_021c018c(int player, int slot, int mode);

void func_ov020_0226440c(Ov020BoardView *board) {
    int slot;
    int angle;
    int x;
    int y;
    int affine;
    Sprite arrow;
    Ov020Point start, end, pos;
    Ov020Point p1, p2, p3, p4, p5;
    int matrix[4];

    if (board->unk5D0 == 0) {
        return;
    }
    arrow.attr01 = 0x80002000;
    arrow.attr2 = 0x14d0;
    if (board->unk5D0 >= 3) {
        func_ov020_02266930(&p1, &board->entries, board->unk5D8, board->unk5DC, 0);
        start = p1;
        if (board->unk5D0 == 3) {
            if (func_ov020_0226525c(&board->markers) != 0 && Touch_IsHeld() != 0) {
                Touch_GetPoint(&end.x, &end.y);
            } else {
                func_ov020_02266930(&p2, &board->entries, board->unk590.location.player, board->unk590.location.area,
                        board->unk590.location.index);
                end = p2;
            }
        } else if (board->unk5E4 > 4) {
            func_ov020_02266930(&p3, &board->entries, board->unk5E0, 7, 0);
            end = p3;
        } else {
            func_ov020_02266930(&p4, &board->entries, board->unk5E0, board->unk5E4, 0);
            end = p4;
        }
        angle = -FX_Atan2Idx(start.x - end.x, start.y - end.y) & 0xffff;
        if (board->unk5D4 < 0x80) {
            if (board->unk5D8 == (gOv020_DuelInfo.localPlayer ^ 1)) {
                angle = (angle - 0x8000) * board->unk5D4 / 0x80 + 0x8000;
            } else {
                angle = (short)angle * board->unk5D4 / 0x80;
            }
            angle &= 0xffff;
            x = start.x;
            y = start.y;
        } else {
            x = start.x + (board->unk5D4 - 0x80) * (end.x - start.x) / 0x80;
            y = start.y + (board->unk5D4 - 0x80) * (end.y - start.y) / 0x80;
        }
        MTX_Rot22_(matrix, gSinCosTable[(angle >> 4) * 2], gSinCosTable[(angle >> 4) * 2 + 1]);
        x -= angle > 0 && angle <= 0x8000 ? 1 : 0;
        y -= angle > 0x4000 && angle <= 0xc000 ? 1 : 0;
        arrow.attr01 = (arrow.attr01 & 0xfe00ff00) | ((y - 16) & 0xff) | (((x - 16) & 0x1ff) << 16);
        affine = NNS_G2dEntryOamManagerAffine(&gOv020_BoardOamManager, matrix);
        arrow.attr01 = (arrow.attr01 & 0xc1fffcff) | 0x100 | (affine << 25);
        arrow.attr2 = (arrow.attr2 & ~0x3ff) | 0xd8;
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &arrow, 1);
        if (board->unk5D4 > 0x80) {
            arrow.attr01 = (arrow.attr01 & 0xfe00ff00) | ((start.y - 16) & 0xff) |
                    (((start.x - 16) & 0x1ff) << 16);
            arrow.attr2 = (arrow.attr2 & ~0x3ff) | 0xe0;
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &arrow, 1);
        }
    }
    for (slot = 0; slot < 5; slot++) {
        if (board->unk5D0 > 2 && slot == board->unk5DC) {
            continue;
        }
        if (Ov020_GetRawCardIdAt(board->unk5D8, slot, 0) == 0) {
            continue;
        }
        if (Ov020_GetCardAnimationBusyValue(
                    Ov020_FetchBoardCardEntry(&board->entries, board->unk5D8, slot, 0)) != 0) {
            continue;
        }
        if (func_ov020_021c018c(board->unk5D8, slot, 1) == 0) {
            continue;
        }
        func_ov020_02266930(&p5, &board->entries, board->unk5D8, slot, 0);
        pos = p5;
        arrow.attr01 = (arrow.attr01 & 0xfe00ff00) | ((pos.y - 16) & 0xff) |
                (((pos.x - 16) & 0x1ff) << 16);
        arrow.attr01 = (arrow.attr01 & 0xc1fffcff) |
                (board->unk5D8 == (gOv020_DuelInfo.localPlayer ^ 1) ? 0x30000000 : 0);
        arrow.attr2 = (arrow.attr2 & ~0x3ff) | 0xd0;
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &arrow, 1);
    }
}
