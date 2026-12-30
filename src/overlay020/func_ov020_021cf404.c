#include "game/ov020_card_word.h"
#include "game/ov020_command.h"
#include "game/ov020_shared.h"

typedef union {
    struct {
        u16 player : 1;
        u16 area : 5;
        u16 index : 8;
        u16 faceUp : 1;
        u16 battlePosition : 1;
    };
    u16 raw;
} UnkCardLocation;

typedef struct {
    u8 pad0[0x298];
    Ov020CardWord unk298[(0x7cc - 0x298) / 4];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u32 unkF98;
} UnkDuel;

extern Ov020PlayerCount data_ov020_0228105c[];
extern Ov020PlayerCount data_ov020_0228106c[];
extern UnkDuel data_ov020_0228104c;
extern u8 data_ov020_02281048[];
extern Ov020PlayerCount data_ov020_02281058[];

extern void func_ov020_021be670(void *dst, Ov020CardWord *card);
extern void func_ov020_021bf7bc(int player);
extern int Ov020_IsCardVisible(int player, int loc, int idx);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void func_ov020_021ca1e4(int player, int bit, int enabled);

void func_ov020_021cf404(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    UnkCardLocation from, to;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (gOv020_CommandQueue.current.b == 0) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        gOv020_CommandQueue.step++;
        if (data_ov020_0228105c[player & 1].count != 0) {
            return;
        }
        data_ov020_0228106c[player & 1].count = 1;
        gOv020_CommandQueue.active = 0;
        return;
    case 1:
        func_ov020_021be670(data_ov020_02281048, &data_ov020_0228104c.players[player & 1].unk298[0]);
        func_ov020_021bf7bc(player);
        from.player = (u16)player;
        to.player = (u16)player;
        from.area = 13;
        to.area = 11;
        from.index = 0;
        to.index = (u16)(data_ov020_02281058[player & 1].count - 1);
        to.battlePosition = 0;
        from.battlePosition = 0;
        from.faceUp = 0;
        to.faceUp = (u16)Ov020_IsCardVisible(to.player, to.area, to.index);
        Ov020_StartScreenCommand(0x18, gOv020_CommandQueue.card.id, from.raw, to.raw);
        gOv020_CommandQueue.step++;
        return;
    case 2:
        if (--gOv020_CommandQueue.current.b != 0) {
            gOv020_CommandQueue.step--;
            return;
        }
        break;
    }
    if ((data_ov020_0228104c.unkF98 >> 2) & 1) {
        func_ov020_021ca1e4(player, 2, 1);
    }
    gOv020_CommandQueue.active = 0;
}
