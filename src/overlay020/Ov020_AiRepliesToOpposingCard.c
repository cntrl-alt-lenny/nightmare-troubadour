typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int Ov020_AiRepliesToOpposingCard(Ov020Effect *effect, Ov020Effect *previous) {
    int target;

    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    switch (previous->id) {
    case 0x12e6:
    case 0x12eb:
    case 0x132d:
    case 0x134c:
    case 0x134d:
    case 0x1364:
    case 0x137c:
    case 0x149b:
        target = Ov020_GetTargetSlot(previous, 0);
        switch (func_ov020_021ca8b8((u8)target, (u8)((u16)target >> 8))->unk0) {
        case 0x10dd:
        case 0x12fe:
            return 0;
        }
        break;
    case 0x10f8:
    case 0x10f9:
    case 0x10fa:
    case 0x10fb:
    case 0x10fc:
    case 0x12e8:
        return 0;
    case 0x10fd:
    case 0x10fe:
    case 0x10ff:
    case 0x1100:
    case 0x1101:
    case 0x12e9:
    case 0x1307:
        if (data_ov020_0228104c[effect->player & 1].unk0 > 1000) {
            return 0;
        }
        break;
    }
    return 1;
}
