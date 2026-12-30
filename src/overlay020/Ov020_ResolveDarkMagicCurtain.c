typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 marked : 1;
    u32 unk0_15 : 17;
} Ov020CardWord;

extern UnkState data_ov020_02280274;
extern Ov020CardWord gOv020_CardListCards[];
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int Ov020_ResolveDarkMagicCurtain(Ov020Effect *effect) {
    if (!effect->effectNegated) {
        switch (data_ov020_02280274.unk4a0) {
        case 0x80:
            if (Ov020_CanSpecialSummon(effect->player) == 0) {
                return 0;
            }
            if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
                return 0;
            }
            if ((func_ov020_021ca8b8(effect->player, 11)->unk14 >> 16) & 1) {
                return 0;
            }
            if (Ov020_CountListableCards(effect->player, effect->id, 0) != 0) {
                return 0x7f;
            }
            func_ov020_021b8a00(effect->player, 13);
            return 0x7e;
        case 0x7f:
            func_ov020_022410f8(effect->player, gOv020_CardListCards, 1, 0);
            return 0x7d;
        case 0x7e:
            func_ov020_02238da8(1 - effect->player);
            return 0x7d;
        case 0x7d:
            Ov020_QueueDeckShuffle(effect->player);
            return 0x7c;
        }
    }
    Ov020_QueueSetPlayerFlag(effect->player, 0x14, 1);
    Ov020_QueueSetPlayerFlag(effect->player, 0x15, 1);
    return 0;
}
