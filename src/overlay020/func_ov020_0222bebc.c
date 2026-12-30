#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

typedef struct {
    u8 pad0[0x298];
    Ov020CardWordView unk298[(0x7cc - 0x298) / 4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020DuelView data_ov020_0228204c;

extern int func_ov020_021bfa10(int player, int cardId);
extern int func_ov020_02240124(int a, int b, int c);

int func_ov020_0222bebc(int player, int cardId) {
    UnkPlayer *state = &data_ov020_0228104c[player & 1];

    data_ov020_0228204c.selectedPlayer = player;
    data_ov020_0228204c.selectedCopy = state->unk298[func_ov020_021bfa10(player, cardId)].player
            + (state->unk298[func_ov020_021bfa10(player, cardId)].index << 1);
    func_ov020_02240124(1, 1, 0);
    return 0;
}
