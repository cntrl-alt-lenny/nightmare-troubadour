#ifndef GAME_OV020_VIEW_H_
#define GAME_OV020_VIEW_H_

#include "game/ov020_board.h"
#include "game/types.h"

typedef struct Ov020CardText {
    struct Script *script;
    u32 unk04, unk08;
} Ov020CardText;

typedef struct {
    u8 pad0[0x90];
    Ov020BoardWord unk90, unk92;
} Ov020_022833c4;
extern Ov020_022833c4 data_ov020_022833c4;

typedef struct Ov020BoardView {
    Ov020BoardEntries entries;
    int unk578, unk57C, unk580, unk584;
    u32 selectable[2];
    Ov020BoardWord unk590, unk592, unk594;
    u8 pad596[0xe];
    int unk5A4;
    u8 pad5A8[0x24];
    int unk5CC, unk5D0, unk5D4;
    u8 pad5d8[0x10];
    int linkTimer;
    u8 pad5ec[0x4c];
} Ov020BoardView;

void Ov020_SetCardTextView(int showText);
void Ov020_UpdateCardText(Ov020CardText *view);

#endif /* GAME_OV020_VIEW_H_ */
