typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk13 : 19;
} UnkEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u8 pad4[0x10];
    UnkEvent unk14;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsMonster(int id);
extern int Card_IsNegationException12D3Or147E(int card);

int Ov020_CanActivateSolemnJudgment(Ov020Effect *effect, Ov020Effect *previous) {
    UnkEvent *event = &effect->unk14;

    switch (effect->event) {
    case 0x1f:
    case 0x20:
    case 0x21:
        if (func_ov020_021ca8b8(event->player, event->slot)->unk0 != 0) {
            return 1;
        }
        break;
    }
    if (previous != 0) {
        if (Card_IsMonster(previous->id) != 0) {
            return 0;
        }
        if (previous->slot > 10) {
            return 0;
        }
        if (previous->category != 0) {
            return 0;
        }
        return Card_IsNegationException12D3Or147E(previous->id) == 0;
    }
    return 0;
}
