typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 unk2_0 : 1;
    u16 unk2_1 : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 2;
    u16 unk2_14 : 2;
    u16 unk4;
    u16 unk6;
    u16 unk8[3];
} Ov020Effect;

extern int func_02029a50(int id);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_CountSpellsAndTraps(int a);

int func_ov020_021bed84(Ov020Effect *effect) {
    int target;

    switch (func_02029a50(effect->id)) {
    case 1:
        return 1;
    case 2:
        target = Ov020_GetTargetSlot(effect, 0);
        return (u8)((u16)target >> 8) >= 5;
    case 3:
        return Ov020_CountSpellsAndTraps(1 - effect->unk2_0) > 0;
    case 4:
        switch (effect->id) {
        case 0x12fd:
        case 0x1517:
            switch (effect->unk2_6) {
            case 0x1f:
            case 0x20:
            case 0x21:
                return 0;
            }
            return 1;
        case 0x14de:
            return effect->unk8[0] == 1;
        }
        return 0;
    }
    return 0;
}
