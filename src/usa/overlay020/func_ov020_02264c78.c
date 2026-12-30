#include "../game/ov020_markers.h"
#include "../game/scene2d.h"
#include "../game/ov020_board.h"
#include "../game/main_shared.h"
#include "../game/ov020_dialog.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"
#include "../game/ov020_view.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

extern int func_ov020_021c7b50(int player);
extern void func_ov020_02268614(Ov020_022834ac *menu, int active);
extern void func_ov020_02265398(void *unused);
extern void Ov020_SetCardTextView(int showText);
extern int func_ov020_0225c9e8(Ov020Dialog *dialog);
extern u32 Touch_IsHeld(void);
extern void Touch_GetPoint(int *x, int *y);
extern int func_ov020_02266384(Ov020BoardMarkers *board, int x, int y);
extern u32 Touch_IsPressed(void);
extern int func_020063c0(void);
extern void func_ov020_0226852c(Ov020_022834ac *menu, int index);
extern u32 func_020064b8(void);
extern int func_ov020_02265408(Ov020BoardMarkers *self);
extern void func_ov020_02268570(Ov020_022834ac *menu);
extern void func_ov020_02265b18(Ov020BoardView *self);
extern void Ov020_UpdateHandView(Ov020HandView *hand);
extern void Ov020_UpdateBoardCard(Ov020BoardCard *card);
extern void Ov020_UpdatePileView(Ov020PileView *pile);
extern void func_ov020_0226c858(void *self, int card);

static inline int IsActive(void) {
    return data_ov020_022806e8.unkAC > 0;
}

void func_ov020_02264c78(Ov020BoardView *board) {
    int player, index;
    int x, y, releaseX, releaseY;
    Ov020BoardWord previous;
    Ov020BoardLocation location;
    int changed, hit;
    Ov020BoardCard *card;
    u32 keys;

    board->unk57C = 0;
    if (func_ov020_021c7b50(gOv020_DuelInfo.localPlayer ^ 1)) {
        board->unk584++;
        if (board->unk584 == 30) {
            func_ov020_02268614(&data_ov020_022810c8, 1);
            func_ov020_02265398(board);
        }
    } else {
        if (board->unk584 != 0 && !func_ov020_021c7b50(gOv020_DuelInfo.localPlayer) &&
                data_ov020_022810c8.active != 0) {
            if (data_ov020_022806e8.unkA4 != 0) {
                Ov020_SetCardTextView(0);
            }
            func_ov020_02268614(&data_ov020_022810c8, 0);
        }
        board->unk584 = 0;
    }
    switch (IsActive()) {
    case 0:
        if ((func_ov020_021c7b50(gOv020_DuelInfo.localPlayer) || board->unk584 >= 15) &&
                !func_ov020_0225c9e8(&data_ov020_022808a0)) {
            if (Touch_IsHeld()) {
                if (func_ov020_0226525c(&board->markers) || data_ov020_022808a0.active != 0) {
                    changed = data_ov020_022806e8.unkA8 != 0;
                    data_ov020_022806e8.unkA8 = 0;
                    Touch_GetPoint(&x, &y);
                    previous.raw = board->unk590.raw;
                    hit = func_ov020_02266384(&board->markers, x, y);
                    if (changed || previous.location.player != board->unk590.location.player ||
                            previous.location.area != board->unk590.location.area ||
                            previous.location.index != board->unk590.location.index) {
                        if (Touch_IsPressed()) {
                            func_0202d568(0x38, -1, 0, 3);
                        }
                    }
                    if (!hit) {
                        board->unk57C = 1;
                    }
                    if (Touch_IsPressed()) {
                        if (hit) {
                            if (board->unk594.raw == board->unk590.raw && func_020063c0()) {
                                switch (data_ov020_022810c8.unk40[1]) {
                                case 0:
                                case 1:
                                    func_ov020_0226852c(&data_ov020_022810c8, 1);
                                    break;
                                }
                            }
                            board->unk594.raw = board->unk590.raw;
                        } else {
                            board->unk594.location.area = 31;
                        }
                    }
                }
            } else if (func_020064b8()) {
                if (func_ov020_0226525c(&board->markers)) {
                    Touch_GetPoint(&releaseX, &releaseY);
                    if (func_ov020_02266384(&board->markers, releaseX, releaseY) &&
                            data_ov020_022810c8.active != 0 && func_ov020_02265408(&board->markers) &&
                            board->unk594.raw == board->unk590.raw) {
                        func_ov020_02268570(&data_ov020_022810c8);
                    }
                }
            } else if (data_ov020_022806e8.unkA8 == 0) {
                func_ov020_02265b18(board);
            }
        }
    }
    for (player = 0; player < 2; player++) {
        Ov020_UpdateHandView(&board->entries.hands[player]);
    }
    for (player = 0; player < 2; player++) {
        for (index = 0; index < 5; index++) {
            Ov020_UpdateBoardCard(&board->entries.extra[player][index]);
        }
        for (index = 0; index <= 10; index++) {
            Ov020_UpdateBoardCard(&board->entries.field[player][index]);
        }
    }
    for (player = 0; player < 2; player++) {
        for (index = 0; index < 4; index++) {
            Ov020_UpdatePileView(&board->entries.piles[player][index]);
        }
    }
    if (board->unk578 != 0) {
        board->unk578--;
        if (board->unk578 == 0 && data_ov020_022806e8.unkA4 != 0) {
            Ov020_SetCardTextView(0);
        }
    }
    board->unk580++;
    if (board->unk5A4 != 0) {
        board->unk5A4--;
    }
    if (board->unk5CC > 0) {
        board->unk5CC--;
    }
    if (board->unk5CC < 0) {
        board->unk5CC++;
    }
    if (board->unk5D0 == 3 && board->unk5D4 < 0x80) {
        board->unk5D4 += 0x10;
    }
    if (board->unk5D0 == 4 && board->unk5D4 < 0x100) {
        board->unk5D4 += 0x10;
    }
    if (data_ov020_022806e8.unkA8 == 2 && data_ov020_022808a0.unkC != 0) {
        func_ov020_0226c858(&data_ov020_022811e0, data_ov020_022808a0.unkC);
    } else {
        card = Ov020_FetchBoardCardEntry(&board->entries, board->unk590.location.player,
                board->unk590.location.area, board->unk590.location.index);
        if (card != 0 && card->active != 0) {
            location = card->location;
            if (location.faceUp || (location.player == gOv020_DuelInfo.localPlayer &&
                    location.area != 13)) {
                func_ov020_0226c858(&data_ov020_022811e0, card->cardId);
            } else {
                func_ov020_0226c858(&data_ov020_022811e0, 0);
            }
        } else {
            func_ov020_0226c858(&data_ov020_022811e0, -1);
        }
    }
    keys = data_020933a0.unk42;
    if ((keys & 0x200) && !(keys & 0x100)) {
        data_ov020_0227fc6c.idle = 1;
        return;
    }
    if ((keys & 2) || ((keys & 0x100) && !(keys & 0x200))) {
        data_ov020_0227fc6c.idle = -1;
        return;
    }
    data_ov020_0227fc6c.idle = 0;
}
