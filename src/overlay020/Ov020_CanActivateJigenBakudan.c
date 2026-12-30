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
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanTribute(int player, int a, int b);

int Ov020_CanActivateJigenBakudan(Ov020Effect *effect) {
    if (effect->event == 2) {
        if (((func_ov020_021ca8b8(effect->player, effect->slot)->unk14 >> 4) & 1) == 0) {
            return 0;
        }
        if (Ov020_CanTribute(effect->player, effect->player, effect->slot) == 0) {
            return 0;
        }
    }
    return 1;
}
