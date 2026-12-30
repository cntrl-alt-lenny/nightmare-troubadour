#include "../game/ov020_markers.h"

#ifndef GAME_OV020_VIEW_H_
#define GAME_OV020_VIEW_H_

#include "../game/ov020_board.h"
#include "game/types.h"

typedef struct {
    char path[0x20];
    int unk20;
    int unk24;
} Ov020Picture;

typedef struct Unk_022835d4 {
    struct Script *unk0;
    struct Script *unk4;
    int unk8;
    int unkc;
    int unk10;
    Ov020Picture unk14[46];
    Ov020Picture unk744[10];
    Ov020Picture unk8d4[2];
    Ov020Picture unk924[6];
    Ov020Picture unka14[2];
    char unka64[10][0x20];
    int unkba4;
    int unkba8;
    int unkbac;
    char padbb0[4];
    int unkbb4;
    int unkbb8;
    int mode;
    int unkbc0;
    int unkbc4;
    int unkbc8;
    int unkbcc;
    char padbd0[8];
    Ov020BoardLocation unkbd8;
    Ov020BoardLocation unkbda[2];
    Ov020BoardLocation unkbde[2];
    char padbe2[0x26];
    int unkc08;
    int unkc0c;
    int unkc10;
    int unkc14[3];
    int unkc20;
    char padc24[0x34];
    int unkc58;
    char padc5c[0x44];
} Unk_022835d4;

extern Unk_022835d4 data_ov020_02280f50;

typedef struct Ov020CardText {
    struct Script *script;
    u32 unk04, unk08;
} Ov020CardText;

typedef struct {
    u8 pad0[0x90];
    Ov020BoardWord unk90, unk92;
} Ov020_022833c4;
extern Ov020_022833c4 data_ov020_02280d40;

typedef struct Ov020BoardView {
    /* The marker routines work on the same board, including its cursor and link list. */
    union {
        Ov020BoardMarkers markers;
        struct {
            Ov020BoardEntries entries;
            int unk578, unk57C, unk580, unk584;
            u32 selectable[2];
            Ov020BoardWord unk590, unk592, unk594;
            u8 pad596[0xe];
            int unk5A4;
            u8 pad5A8[0x24];
            int unk5CC, unk5D0, unk5D4;
            int unk5D8, unk5DC, unk5E0, unk5E4;
            int linkTimer;
            u8 pad5ec[0x4c];
        };
    };
} Ov020BoardView;

void Ov020_SetCardTextView(int showText);
void Ov020_UpdateCardText(Ov020CardText *view);

extern Ov020BoardView data_ov020_02280840;
extern Ov020CardText data_ov020_02280f40;

#endif /* GAME_OV020_VIEW_H_ */
