typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 11;
    u16 unk2_12 : 2;
    u16 unk2_14 : 2;
    int unk4[5];
} Ov020Effect;

typedef struct {
    char pad0[0x9e8];
    u32 unk9e8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int data_ov020_0227c610[];

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_0222bacc(Ov020Effect *effect);
extern void Ov020_QueueShowCardEffect(int player, u16 cardId);
extern unsigned int Ov020_DestroySlotsBySourceCardId(int player, int sourceCardId, int mask);

int func_ov020_02234f58(int player) {
    while (data_ov020_0228204c.unk9e8 < 2) {
        int id = data_ov020_0227c610[data_ov020_0228204c.unk9e8];
        if (Ov020_SlotHasEffect(player, 0xb, id) != 0) {
            Ov020Effect effect = {0};
            int mask;
            effect.id = (u16)id;
            effect.player = (u16)player;
            effect.unk2_12 = 0;
            mask = func_ov020_0222bacc(&effect);
            if (mask != 0) {
                Ov020_QueueShowCardEffect(player, effect.id);
                Ov020_DestroySlotsBySourceCardId(player, effect.id, mask);
                data_ov020_0228204c.unk9e8++;
                return 0;
            }
        }
        data_ov020_0228204c.unk9e8++;
    }
    return 1;
}
