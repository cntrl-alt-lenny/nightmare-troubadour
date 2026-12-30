typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4b0];
    int unk4b0;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern int func_ov020_021c6c60(int player, int slot);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern int Ov020_TributeOwnSlot(int player, int slot);

int func_ov020_0221ad80(Ov020Effect *effect) {
    int player;
    int slot;
    int i;

    switch (data_ov020_02280274.unk4b0) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        if (gOv020_PlayerTypes[effect->player] == 1) {
            for (i = 0; i < 2; i++) {
                player = (i == 0) ^ effect->player;
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov020_EffectFitsSlot(effect, player, slot)) {
                        Ov020_AppendEffectChoice(effect, func_ov020_021c6c60(player, slot));
                        Ov020_TributeOwnSlot(player, slot);
                        return 1;
                    }
                }
            }
            return 1;
        }
        func_ov020_021b8a00(effect->player, 0x12);
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc()) {
            player = data_ov020_0228204c.unkA2C;
            slot = data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34;
            Ov020_AppendEffectChoice(effect, func_ov020_021c6c60(player, slot));
            Ov020_TributeOwnSlot(player, slot);
            return 1;
        }
        data_ov020_02280274.unk4b0--;
        return 0;
    default:
        return 0;
    }
}
