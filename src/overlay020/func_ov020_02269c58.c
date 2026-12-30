#include "game/ov020_markers.h"
#include "game/ov020_board.h"
#include "game/types.h"
#include "game/background_load.h"
#include "game/ov020_duel_info.h"

extern const char data_ov020_0227ef58[];
extern const char data_ov020_0227ef70[];
extern const char data_ov020_0227ef88[];
extern const char data_ov020_0227efa4[];
extern const char data_ov020_0227efc0[];
extern const char data_ov020_0227efdc[];

extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);
extern void func_ov020_0225ad18(void);
extern void func_ov020_0225a214(void);
extern void Ov020_InitPileView(Ov020PileView *pile, int player, int area);
extern void Ov020_InitHandView(Ov020HandView *hand, int player);

static inline void loadSprites(const char *path, int extendedPalette, int tileOffset, int paletteOffset) {
    GraphicsLoadRequest load;
    void *file = func_02006d98(path, 4);

    func_0201bafc(&load);
    load.file = file;
    load.layer = 9;
    if (extendedPalette) {
        load.useExtendedPalette = 1;
    }
    load.tileOffset = tileOffset;
    load.paletteOffset = paletteOffset;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}

void func_ov020_02269c58(Ov020BoardMarkers *board) {
    int player, i;

    board->previewTicks = 0;
    board->tick = 0;
    board->markCount = 0;
    board->markFade = 0;
    board->linkCount = 0;
    board->linkTimer = 0;
    board->cursor.player = (u16)gOv020_DuelInfo.localPlayer;
    board->cursor.area = 11;
    board->cursor.index = 0;
    board->cursor.visible = 0;
    loadSprites(data_ov020_0227ef58, 0, 0, 0);
    loadSprites(data_ov020_0227ef70, 1, 0x6800, 0x200);
    loadSprites(data_ov020_0227ef88, 1, 0x7400, -1);
    loadSprites(data_ov020_0227efa4, 1, 0x7800, -1);
    loadSprites(data_ov020_0227efc0, 1, 0x8600, -1);
    loadSprites(data_ov020_0227efdc, 0, 0x8d00, 0x80);
    func_ov020_0225ad18();
    func_ov020_0225a214();
    for (player = 0; player < 2; player++) {
        for (i = 0; i < 4; i++) {
            Ov020_InitPileView(&board->entries.piles[player][i], player, i + 12);
        }
        Ov020_InitHandView(&board->entries.hands[player], player);
    }
}
