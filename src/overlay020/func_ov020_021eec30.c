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
    u16 unk4_0 : 1;
    u16 unk4_1 : 1;
    u16 unk4_2 : 1;
    u16 unk4_3 : 2;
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
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_HasResolveEffectHandler(Ov020Effect *effect);
extern u32 Card_GetIcon(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021eec30(Ov020Effect *effect) {
    if (effect->unk4_1) {
        return 0;
    }
    if (!Ov020_HasResolveEffectHandler(effect)) {
        return 0;
    }
    if (effect->unk4_2) {
        switch (Card_GetIcon(effect->id)) {
        case 2:
        case 3:
            break;
        default:
            switch (effect->id) {
            case 0xfee:
            case 0x1103:
            case 0x1231:
            case 0x1238:
            case 0x1243:
            case 0x12d2:
            case 0x12de:
            case 0x13eb:
            case 0x13f0:
            case 0x1432:
            case 0x14b2:
            case 0x1514:
            case 0x166c:
            case 0x16a2:
            case 0x1710:
            case 0x17f6:
                if (effect->unk2_12 != 0) {
                    return 0;
                }
                break;
            default:
                return 0;
            }
        }
    }
    switch (Card_GetIcon(effect->id)) {
    case 2:
    case 3:
    case 4:
        switch (effect->id) {
        case 0x1232:
        case 0x146f:
        case 0x150d:
        case 0x15ee:
            break;
        default:
            if (effect->unk2_12 != 2) {
                if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->player +
                        func_ov020_021ca8b8(effect->player, effect->slot)->index * 2) {
                    return 0;
                }
            }
            break;
        }
    }
    return 1;
}
