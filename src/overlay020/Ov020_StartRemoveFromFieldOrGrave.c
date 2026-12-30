typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u8 pad4[4];
    u16 unk8;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x4ac];
    int unk4ac;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    u32 unkA04;
    u8 padA08[0xa2c - 0xa08];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_021c9d34(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_QueueShowCardEffect(int player, u16 cardId);
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_CountMonsters(int player);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern UnkCard *func_ov020_021b9a04(int order);
extern void func_ov020_021d4874(int player, UnkCard *card, int opposing);
extern int func_ov020_021eb378(Ov020Effect *effect, int player, int slot);

int Ov020_StartRemoveFromFieldOrGrave(Ov020Effect *effect, Ov020Effect *previous) {
    int fromField;
    u32 i;

    fromField = Ov020_SlotHasEffect(effect->player, 0xb, 0x14a0);
    if (data_ov020_02280274.unk4ac == 0) {
        Ov020_StartMarkOncePerTurn(effect, previous);
        effect->unk8 = 0;
        if (!func_ov020_021c9d34(effect->player)) {
            return -1;
        }
        if (!fromField) {
            if (!Ov020_CountListableCards(effect->player, effect->id, 0)) {
                return -1;
            }
        }
    }
    if (fromField) {
        switch (data_ov020_02280274.unk4ac) {
        case 0:
            Ov020_QueueShowCardEffect(effect->player, 0x14a0);
            func_ov020_021b8a00(effect->player, 0x50);
            data_ov020_02280274.unk4ac++;
            return 0;
        case 1:
            if (!Ov020_CountMonsters(effect->player)) {
                return 1;
            }
            func_ov020_0222c53c(func_ov020_021eb378);
            data_ov020_02280274.unk4ac++;
            return 0;
        case 2:
            if (func_ov020_0222c4dc()) {
                Ov020_RemoveSlotFromPlay(effect, data_ov020_0228204c.unkA2C,
                        data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34, 0);
                effect->unk8++;
                if (effect->unk8 == 3) {
                    return 1;
                }
                data_ov020_02280274.unk4ac--;
            } else {
                if (effect->unk8 != 0) {
                    return 1;
                }
            }
            return 0;
        }
    } else {
        switch (data_ov020_02280274.unk4ac) {
        case 0:
            func_ov020_021b8a00(effect->player, 0x56);
            data_ov020_02280274.unk4ac++;
            return 0;
        case 1:
            func_ov020_021b9ef0(effect->player, 0x2a, effect->id, 0);
            data_ov020_02280274.unk4ac++;
            return 0;
        case 2:
            for (i = 0; i < data_ov020_0228204c.unkA04; i++) {
                func_ov020_021d4874(effect->player, func_ov020_021b9a04(i + 1), 0);
            }
            effect->unk8 = data_ov020_0228204c.unkA04;
            data_ov020_02280274.unk4ac++;
            return 0;
        }
    }
    return 1;
}
