typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState gOv020_Chain;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void Ov020_RequestChooseEffectTarget(int player, u16 id, int effectPlayer);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int func_ov020_021be900(int arg0, int arg1);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);

int Ov020_ResolveEctoplasmer(Ov020Effect *effect) {
    int player;
    int slot;

    switch (gOv020_Chain.unk4a0) {
    case 0x80:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 0;
        }
        Ov020_RequestChooseEffectTarget(data_ov020_0228204c.unk9B0, effect->id, effect->player);
        return 0x7f;
    case 0x7f:
        player = (u8)data_ov020_02282a4c.unk6c;
        slot = (u8)(data_ov020_02282a4c.unk6c >> 8);
        Ov020_TributeOwnSlot(player, slot);
        Ov020_DealEffectDamage(effect, 1 - data_ov020_0228204c.unk9B0,
                (func_ov020_021be900(player, slot) + 1) >> 1);
        return 0;
    }
    return 0;
}
