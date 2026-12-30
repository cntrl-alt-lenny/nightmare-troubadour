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
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern int func_ov020_021bdcc0(int player, int idx);
extern int Card_IsRitualMonster(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021daea0(int player, int copy);

int func_ov020_021d4a08(Ov020Effect *effect, int player, Unk_Card *card) {
    if (func_ov020_021bdcc0(player, card->player + (card->index << 1)) >= 0) {
        int opposing = effect->player != player ? 1 : 0;
        u32 count = data_ov020_02281058[player & 1].unk0;
        int area = Card_IsRitualMonster(card->id) ? 12 : 11;

        int copy = card->player + (card->index << 1);

        Ov020_QueueCommand(0x3e, (u16)(((copy & 0xff) << 6) | ((player & 1) | 0x1e)),
                (u16)((player & 1) | ((area & 0x1f) << 1) | ((u8)count << 6)), (u16)opposing);
        if (Card_IsRitualMonster(card->id) == 0) {
            func_ov020_021daea0(effect->player, card->player + (card->index << 1));
        }
        return 1;
    }
    return 0;
}
