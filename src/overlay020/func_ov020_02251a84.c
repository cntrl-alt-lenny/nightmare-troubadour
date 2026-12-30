typedef unsigned char u8;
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
    u32 card;
    int (*function)(Ov020Effect *effect, Ov020Effect *previous);
} CardFunctionEntry;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa1c];
    int unkA1C;
    u8 padA20[8];
    int unkA28;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021efeb0(Ov020Effect *effect, Ov020Effect *other);
extern int func_ov020_021efb00(Ov020Effect *effect, Ov020Effect *other);
extern int func_ov020_021ee094(Ov020Effect *self);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern int func_ov020_021c5f0c(int player, u32 cardId);
extern int func_ov020_02244768(int player);

int func_ov020_02251a84(int player, const CardFunctionEntry *rule) {
    int slot;
    int handIndex;
    u32 id = rule->card;

    for (slot = 0; slot <= 10; slot++) {
        if (id == func_ov020_021ca8b8(player, slot)->card.id &&
            !((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) &&
            !((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1)) {
            Ov020Effect effect = {0};
            int canUse;

            effect.id = (u16)id;
            effect.player = (u16)player;
            effect.slot = (u16)slot;
            effect.swapPlayer = 0;
            effect.copy = (u16)(func_ov020_021ca8b8(player, slot)->card.copyLow +
                func_ov020_021ca8b8(player, slot)->card.copyHigh * 2);
            if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
                canUse = func_ov020_021efeb0(&effect, 0);
            } else {
                canUse = func_ov020_021efb00(&effect, 0);
            }
            if (canUse && !func_ov020_021ee094(&effect) && rule->function(&effect, 0)) {
                data_ov020_0228204c.unkA28 = player;
                func_ov020_0222c098(player, slot, 0, 3);
                data_ov020_0228204c.unkA1C = 1;
                return 1;
            }
        }
    }

    handIndex = func_ov020_021c5f0c(player, rule->card);
    if (handIndex >= 0 && func_ov020_02244768(player)) {
        Ov020Effect effect = {0};

        effect.id = data_ov020_0228104c[player & 1].hand[handIndex].id;
        effect.player = (u16)player;
        effect.slot = 11;
        effect.swapPlayer = 0;
        effect.copy = (u16)(data_ov020_0228104c[player & 1].hand[handIndex].copyLow +
            data_ov020_0228104c[player & 1].hand[handIndex].copyHigh * 2);
        if (func_ov020_021efb00(&effect, 0) && !func_ov020_021ee094(&effect) &&
            rule->function(&effect, 0)) {
            data_ov020_0228204c.unkA28 = player;
            func_ov020_0222c098(player, 11, handIndex, 3);
            data_ov020_0228204c.unkA1C = 1;
            return 1;
        }
    }
    return 0;
}
