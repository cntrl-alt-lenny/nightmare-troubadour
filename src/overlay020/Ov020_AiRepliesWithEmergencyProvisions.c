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
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsMonster(int id);
extern u32 Card_GetIcon(int id);

int Ov020_AiRepliesWithEmergencyProvisions(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player && previous->slot >= 5 && previous->slot < 10) {
        if (previous->copy == func_ov020_021ca8b8(previous->player, previous->slot)->player +
                    func_ov020_021ca8b8(previous->player, previous->slot)->index * 2 &&
                !Card_IsMonster(previous->id) &&
                Card_GetIcon(previous->id) != 3 && Card_GetIcon(previous->id) != 4) {
            switch (previous->id) {
            case 0x1102:
            case 0x1231:
            case 0x1238:
            case 0x1400:
            case 0x1514:
            case 0x159c:
                return 0;
            default:
                return 1;
            }
        }
    }
    return 0;
}
