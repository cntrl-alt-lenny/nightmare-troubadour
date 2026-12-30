#include "game/scene2d.h"
#include "game/background_load.h"
#include "game/card_stats.h"
#include "game/ov022_core.h"

/* The small picture of a card; slots 0 to 9 are the player's, 10 to 19 the opponent's. */
void Ov022_LoadTradeCard(int slot, int card) {
    GraphicsLoadRequest picture;
    void *file = func_02027188(card);

    func_0201bafc(&picture);
    picture.layer = LAYER_DB_OBJ;
    picture.tileOffset = slot * 0x400 + TRADE_CARD_PICTURES;
    picture.useExtendedPalette = 1;
    picture.file = file;
    picture.paletteOffset = card != 0 ? -1 : 0x400;
    GraphicsLoad_Run(&picture);
    func_02006d70(file);
}
