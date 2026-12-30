typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} CardWord;

typedef struct {
    u8 pad0[0x158];
    CardWord hand[1];
    u8 pad15c[0x670];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa50];
    int unkA50;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x5e];
    u16 unk5e;
} Unk_02282a4c;

extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_0223aec8(int player, int area, int index) {
    if (player == data_ov020_0228204c.unkA50 && area == 0xb) {
        u16 flags = data_ov020_02282a4c.unk5e;
        int monstersOnly = flags & 1;
        int trapsOnly = flags & 4;
        int spellsOnly = flags & 8;
        int id = data_ov020_0228104c[player & 1].hand[index].id;

        if (monstersOnly && Card_IsMonster(id) == 0) {
            return 0;
        }
        if (spellsOnly && Card_GetType(id) != 0x16) {
            return 0;
        }
        if (trapsOnly && Card_GetType(id) == 0x16) {
            return 0;
        }
        return Ov020_SlotHasEffectValue(player, 0xb, 0x12a1,
                       data_ov020_0228104c[player & 1].hand[index].unk0_13 +
                               data_ov020_0228104c[player & 1].hand[index].unk0_22 * 2) ? 0 : 0x800;
    }
    return 0;
}
