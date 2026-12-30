typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 2;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    UnkCard card;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    int player;
    u8 pad4[0x18];
    int unk1c;
} Ov020Battle;

typedef struct {
    u8 pad0[0xa04];
    int unka04;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Ov020Battle gOv020_Battle;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_AskForCoinChoice(int text);
extern void func_ov020_02238c34(int player, int slot, int arg2, int arg3);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveFairyBox(Ov020Effect *effect) {
    if (effect->unk4_2) {
        return 0;
    }
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->card.player +
                            func_ov020_021ca8b8(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (effect->event != 0x12 && effect->event != 0x13) {
            return 0;
        }
        if (gOv020_Battle.player == effect->player) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.unka04 = Ov020_Random(2);
        } else {
            Ov020_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        func_ov020_02238c34(effect->player, effect->slot, 1, data_ov020_0228204c.unka04 == 0);
        return 0x7e;
    case 0x7e:
        if (data_ov020_02282a4c.unk6e != 0) {
            Ov020_QueueAddSlotEffect(gOv020_Battle.player, gOv020_Battle.unk1c,
                                     (u16)((u8)effect->player | ((u8)effect->slot << 8)), 7, 0);
        }
        return 0xa;
    }
    return 0;
}
