typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    int turnCount;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveSetLastTurnOfHalvedStats(Ov020Effect *effect) {
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->copyLow
            + func_ov020_021ca8b8(effect->player, effect->slot)->copyHigh * 2) {
        return 0;
    }
    if (func_ov020_021ca8b8(effect->player, effect->slot)->unkC != 0) {
        Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3,
                data_ov020_0228204c.turnCount + 1
                + (data_ov020_0228204c.turnPlayer == effect->player));
    }
    return 0;
}
