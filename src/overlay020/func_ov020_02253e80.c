typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 handCount;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x148];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef int (*Filter)(int player, int slot, int index);

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021c346c(int player, int cardId, int exceptPosition);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_0224fd68(int player, Filter filter);
extern int Card_IsMonster(int id);
extern int func_0202af8c(int card);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_021c6078(int player, int copy);
extern int Ov020_AiFindPreferredTribute(int player, int forSummon);
extern int func_ov020_02254040(void);

int func_ov020_02253e80(Ov020Effect *effect) {
    int excluded;
    int i;
    int id;

    if (func_ov020_021c346c(1 - effect->player, 0, -1) > 0 &&
            !((func_ov020_021ca8b8(effect->player, 11)->unk14 >> 17) & 1)) {
        /* the filter ignores the arguments it is called with */
        excluded = func_ov020_0224fd68(effect->player, (Filter)func_ov020_02254040);
        i = 0;
        if (i < data_ov020_02281058[effect->player & 1].handCount) {
            do {
                id = data_ov020_0228104c[effect->player & 1].hand[i].id;
                if (i != excluded && Card_IsMonster(id) != 0 && func_0202af8c(id) == 0 &&
                        Ov020_CountFreeMonsterZones(effect->player) != 0) {
                    Ov020CardWord *card = &data_ov020_0228104c[effect->player & 1].hand[i];
                    int level = func_ov020_021c6078(effect->player,
                            card->copyLow + card->copyHigh * 2);

                    if (level >= 7) {
                        if (Ov020_AiFindPreferredTribute(effect->player, 1) >= 0) {
                            return 1;
                        }
                    } else if (level >= 5) {
                        return 1;
                    }
                }
                i++;
            } while (i < data_ov020_0228104c[effect->player & 1].handCount);
        }
    }
    return 0;
}
