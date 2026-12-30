typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 1;
    u16 unk4_1 : 1;
    u16 unk4_2 : 1;
    u16 unk4_3 : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202b314(int id);

int Ov020_ResolveRoyalCommand(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->player
            + func_ov020_021ca8b8(effect->player, effect->slot)->index * 2) {
        return 0;
    }
    if (previous != 0 && func_0202b314(previous->id) == 1) {
        previous->unk4_1 = 1;
        previous->unk4_2 = previous->unk4_1;
        previous->unk4_3 = previous->unk4_2;
    }
    return 0;
}
