typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    char pad4[0x7c8];
} UnkPlayer;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    char pad0[0xa3c];
    int unkA3C;
} Unk_0228204c;

extern UnkPlayer data_ov020_0228104c[];
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021ef4f0(Ov020Effect *effect);
extern int func_0202a97c(int id);
extern int func_ov020_021edb44(Ov020Effect *effect);
extern int Ov020_CountActiveCards(int id);
extern u32 Card_GetIcon(int id);
extern int Ov020_FindFreeSpellZone(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void *Ov020_GetCardWordByCopy(int copy);
extern int func_ov020_0222b798(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_021bbe28(void *dst, int size);

int func_ov020_021ef2ec(Ov020Effect *effect, Ov020Effect *other) {
    int side = effect->player ^ effect->swapPlayer;
    int cost;

    if (func_ov020_021ef4f0(effect)) {
        return 0;
    }
    if (other) {
        int speed = func_0202a97c(effect->id);

        if (speed < func_0202a97c(other->id)) {
            return 0;
        }
    }
    cost = func_ov020_021edb44(effect);
    if (effect->slot == 11) {
        cost += Ov020_CountActiveCards(0x132c) * 500;
    }
    if (data_ov020_0228104c[side & 1].unk0 <= cost) {
        if (side == gOv020_DuelInfo.unk4) {
            data_ov020_0228204c.unkA3C = 23;
        }
        return 0;
    }
    if (effect->slot == 11 && effect->unk2_12 == 0 && Card_GetIcon(effect->id) != 2) {
        int slot = Ov020_FindFreeSpellZone(effect->player);
        int result;

        func_ov020_021ca8b8(effect->player, slot)->unkC = 1;
        func_ov020_021ca8b8(effect->player, slot)->card =
            *(Ov020CardWord *)Ov020_GetCardWordByCopy(effect->copy);
        effect->slot = (u16)slot;
        result = func_ov020_0222b798(effect, other);
        effect->slot = 11;
        func_ov020_021bbe28(func_ov020_021ca8b8(effect->player, slot), sizeof(Unk_021ca8b8));
        return result;
    }
    return func_ov020_0222b798(effect, other);
}
