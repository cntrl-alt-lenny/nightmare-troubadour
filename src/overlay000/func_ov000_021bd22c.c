#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    u16 unkC[80];
    u16 unkAC[15];
    u16 unkCA[15];
} Deck;

typedef struct {
    u8 pad0[0x18];
    Deck unk18;
} Unk_021bd22c;

extern u32 func_ov000_021bd090(void);
extern void func_ov000_021bce5c(u32 value);
extern int func_ov000_021bc994(int id);
extern int func_ov000_021bcdf0(int id, int index);
extern u32 func_ov000_021bc8bc(int id, int index);
extern int Card_GetFrame(int id);

void func_ov000_021bd22c(Unk_021bd22c *arg0) {
    Deck *deck;
    u32 value;
    int i, j, id, count;

    value = func_ov000_021bd090();
    if (value)
        func_ov000_021bce5c(value);
    MI_CpuClear32(deck = &arg0->unk18, sizeof(Deck));
    arg0->unk18.unk0 = 0;
    deck->unk8 = 0;
    deck->unk4 = 0;
    for (i = 0; i < func_ov000_021bc994(1); i++) {
        id = func_ov000_021bcdf0(1, i);
        count = func_ov000_021bc8bc(1, i);
        if (Card_GetFrame(id) == 2) {
            for (j = 0; j < count; j++)
                deck->unkCA[deck->unk8++] = id;
        } else {
            for (j = 0; j < count; j++)
                deck->unkC[deck->unk0++] = id;
        }
    }
    for (i = 0; i < func_ov000_021bc994(2); i++) {
        id = func_ov000_021bcdf0(2, i);
        count = func_ov000_021bc8bc(2, i);
        for (j = 0; j < count; j++)
            deck->unkAC[deck->unk4++] = id;
    }
}
