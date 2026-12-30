typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    int unk8[4];
} Ov020Effect;

extern UnkCount data_ov020_02281058[];

extern int func_ov020_021c26cc(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);
extern int Ov020_AiCompareBoards(int player);
extern int Ov020_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown, int includeFieldZone);
extern int func_0202b314(int id);

int func_ov020_022560d0(int player, int slot) {
    int id;

    if (func_ov020_021c26cc(player, slot) != 0) {
        id = func_ov020_021ca8b8(player, slot)->id;
        switch (id) {
        case 0x16fa:
            return 1;
        case 0x11f5:
            return data_ov020_02281058[player & 1].unk0 <= 5;
        case 0xffa:
        case 0x1086:
        case 0x119b:
        case 0x11c3:
        case 0x1200:
        case 0x1227:
        case 0x152a:
        case 0x152b: {
            Ov020Effect effect = { 0 };

            effect.player = player;
            effect.slot = slot;
            effect.id = id;
            effect.copy = func_ov020_021ca8b8(player, slot)->copyLow + func_ov020_021ca8b8(player, slot)->copyHigh * 2;
            effect.category = 1;
            if (Ov020_CountFittingSlotsOf(&effect, 1 - player) == 0) {
                return 0;
            }
            break;
        }
        case 0x1331:
        case 0x1369:
            if (Ov020_AiCompareBoards(player) >= 0) {
                return 0;
            }
            break;
        case 0x11f0:
            if (Ov020_CountSpellsAndTrapsWithFilters(1 - player, 0, 1, 1) < 2) {
                return 0;
            }
            break;
        }
        return func_0202b314(id);
    }
    return 0;
}
