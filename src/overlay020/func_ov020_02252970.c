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
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_02244818(int player, int id);
extern int func_0202a61c(int id);

int func_ov020_02252970(Ov020Effect *effect) {
    int i;

    if (func_ov020_02244818(effect->player, 0x12be) != 0) {
        return 1;
    }
    if (func_ov020_02244818(effect->player, 0xfbb) != 0) {
        return 1;
    }
    for (i = 0; i <= 10; i++) {
        if (func_ov020_021ca8b8(effect->player, i)->id != 0 &&
                func_ov020_021ca8b8(effect->player, i)->unkC != 0) {
            if (func_0202a61c(func_ov020_021ca8b8(effect->player, i)->id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
