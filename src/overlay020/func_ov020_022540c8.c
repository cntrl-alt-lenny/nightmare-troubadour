typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk_bit14 : 8;
    u32 copy : 7;
    u32 unk_bit29 : 3;
} Ov020CardWord;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkc;
    u8 pad10[0x148];
    Ov020CardWord unk158[0x50];
    u8 pad298[0x534];
} UnkPlayer;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
} Unk_021ca8b8;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021c346c(int player, int cardId, int exceptPosition);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsMonster(int id);
extern int func_0202af8c(int card);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c6078(int player, int copy);
extern int Ov020_AiFindPreferredTribute(int player, int forSummon);

int func_ov020_022540c8(Ov020Effect *effect) {
    u32 i;

    if (func_ov020_021c346c(1 - effect->player, 0, -1) > 0 &&
            !((func_ov020_021ca8b8(effect->player, 11)->unk14 >> 17) & 1)) {
        i = 0;
        if (i < data_ov020_02281058[effect->player & 1].unk0) {
            do {
                int id = data_ov020_0228104c[effect->player & 1].unk158[i].id;

                if (Card_IsMonster(id) != 0 && func_0202af8c(id) == 0 &&
                        Ov020_CountFreeMonsterZones(effect->player) != 0) {
                    Ov020CardWord *entry = &data_ov020_0228104c[effect->player & 1].unk158[i];
                    int level = func_ov020_021c6078(effect->player, entry->player + entry->copy * 2);

                    if (level >= 7) {
                        if (Ov020_AiFindPreferredTribute(effect->player, 1) >= 0) {
                            return 1;
                        }
                    } else if (level >= 5) {
                        return 1;
                    }
                }
                i++;
            } while (i < data_ov020_0228104c[effect->player & 1].unkc);
        }
    }
    return 0;
}
