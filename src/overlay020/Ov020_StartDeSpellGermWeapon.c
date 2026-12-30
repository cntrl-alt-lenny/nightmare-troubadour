typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int unk4ac;
} UnkState;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0xa2c];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState gOv020_Chain;
extern Unk_Player gOv020_Duel_DeckCount[];
extern Unk_0228204c data_ov020_0228204c;
extern void Ov020_ShowPrompt(int player, int text);
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int Ov020_IsTargetPicked(void);
extern int Ov020_TributeOwnSlot(int player, int slot);

int Ov020_StartDeSpellGermWeapon(Ov020Effect *effect) {
    int count = gOv020_Duel_DeckCount[(1 - effect->player) & 1].unk0;

    switch (gOv020_Chain.unk4ac) {
    case 0:
        Ov020_ShowPrompt(effect->player, 0x74);
        effect->targets[2] = 0;
        gOv020_Chain.unk4ac++;
        return 0;
    case 1:
        if (Ov020_CountFittingSlots(effect) == 0) {
            return 1;
        }
        if (effect->targets[2] >= count) {
            return 1;
        }
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        gOv020_Chain.unk4ac++;
        return 0;
    case 2:
        if (Ov020_IsTargetPicked()) {
            Ov020_TributeOwnSlot(data_ov020_0228204c.unkA2C,
                    data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
            effect->targets[2]++;
            gOv020_Chain.unk4ac--;
            return 0;
        }
        if (effect->targets[2] != 0) {
            return 1;
        }
        gOv020_Chain.unk4ac--;
        return 0;
    }
    return 0;
}
