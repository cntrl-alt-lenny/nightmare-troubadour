#include "game/memory_clear.h"

typedef unsigned short u16;
typedef int BOOL;

typedef struct CardText {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    char pad18[0x8];
    int unk20;
    char pad24[0x34];
    int unk58;
    int unk5C;
    int unk60;
} CardText;

extern CardText gCardText;
extern BOOL Wireless_HasActivity(void);
extern u16 *Layer_GetMap(int layer);
extern void func_02028780(int visible);
extern void func_02028a78(void);
extern void func_02028898(int nextPage);
extern void func_020281dc(void);

void func_02028c58(int id) {
    if (!gCardText.unk0) {
        return;
    }
    gCardText.unk20 = id > 0 ? 1 : 0;
    if (!gCardText.unk20) {
        gCardText.unk4 = id;
        if (Wireless_HasActivity()) {
            MI_CpuClearFast(Layer_GetMap(gCardText.unk5C), 0x3c);
            MI_CpuClearFast(Layer_GetMap(gCardText.unk5C) + 0x20, 0x3c);
        } else {
            MI_CpuClearFast(Layer_GetMap(gCardText.unk5C), 0x80);
        }
        func_02028780(0);
        return;
    }
    if (gCardText.unk4 == id) {
        return;
    }
    gCardText.unk4 = id;
    func_02028a78();
    func_02028898(0);
    func_020281dc();
}
