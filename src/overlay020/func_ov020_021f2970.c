typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    int player;
    int other;
} Ov020Battle;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021f2970(Ov020Effect *effect) {
    if (effect->event == 0x14 && gOv020_Battle.player != gOv020_Battle.other &&
        func_ov020_021ca8b8(effect->player, effect->slot)->unk8 != 0) {
        return 1;
    }
    return 0;
}
