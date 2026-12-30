typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int unk4ac;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState gOv020_Chain;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern void Ov020_ShowPrompt(int player, int text);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0224e1c8(int player, int card, int filter);
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int Ov020_IsTargetPicked(void);
extern int Ov020_SendSlotsToGrave(Ov020Effect *effect, int mask);

int Ov020_StartCathedralOfNobles(Ov020Effect *effect) {
    switch (gOv020_Chain.unk4ac) {
    case 0:
        Ov020_ShowPrompt(effect->player, 0x3a);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, (int)Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        gOv020_Chain.unk4ac++;
        return 0;
    case 1:
        if (Ov020_IsTargetPicked()) {
            gOv020_Chain.unk4ac++;
            return 0;
        }
        gOv020_Chain.unk4ac--;
        return 0;
    case 2: {
        int player = data_ov020_0228204c.unkA2C;
        int slot = data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34;

        Ov020_SendSlotsToGrave(effect, (1 << (slot + (player << 4)))
                | (1 << (effect->slot + (effect->player << 4))));
        return 1;
    }
    }
    return 1;
}
