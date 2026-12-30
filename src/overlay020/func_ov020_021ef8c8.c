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
    char pad0[0xf98];
    u32 unkF98;
} Unk_0228104c;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    char pad0[0x9b0];
    int unk9B0;
    char pad9B4[4];
    int unk9B8;
    char pad9BC[0x80];
    int unkA3C;
} Unk_0228204c;

extern Unk_0228104c data_ov020_0228104c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;

extern int func_0202a97c(int id);
extern int func_ov020_021f035c(int player, int slot);
extern int func_ov020_021beeb8(int id, int event);

int func_ov020_021ef8c8(Ov020Effect *effect, Ov020Effect *previous) {
    int side = effect->player ^ effect->swapPlayer;

    if (previous) {
        int speed = func_0202a97c(effect->id);

        if (speed < func_0202a97c(previous->id)) {
            return 0;
        }
        if (func_0202a97c(effect->id) < 2) {
            return 0;
        }
        if (func_ov020_021f035c(effect->player, effect->slot)) {
            return 0;
        }
    } else if (func_0202a97c(effect->id) < 2) {
        if (effect->event > 5) {
            int summoned = 0;

            if (effect->slot <= 4) {
                if (effect->event == 6 || (int)effect->event == 7 || effect->event == 8) {
                    summoned = 1;
                }
            }
            if (summoned == 0) {
                if (side == gOv020_DuelInfo.unk4) {
                    data_ov020_0228204c.unkA3C = 22;
                }
                return 0;
            }
        }
        switch (effect->id) {
        case 0x1147:
        case 0x11ea:
        case 0x131e:
        case 0x1367:
            break;
        default:
            if (!(data_ov020_0228204c.unk9B0 == side &&
                    (data_ov020_0228204c.unk9B8 == 2 || data_ov020_0228204c.unk9B8 == 4))) {
                if (side == gOv020_DuelInfo.unk4) {
                    data_ov020_0228204c.unkA3C = 22;
                }
                return 0;
            }
            break;
        }
    }
    if ((data_ov020_0228104c.unkF98 & 1) && func_ov020_021beeb8(effect->id, effect->event) == 0) {
        if (side == gOv020_DuelInfo.unk4) {
            data_ov020_0228204c.unkA3C = 21;
        }
        return 0;
    }
    return 1;
}
