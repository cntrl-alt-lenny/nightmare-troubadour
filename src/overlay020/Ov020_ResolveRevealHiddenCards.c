typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 targets[5];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

/* No parameter list: the filter passed here is defined without parameters, others take some. */
typedef int (*TargetFilter)();

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];

extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void func_ov020_021d5e88(int player, int slot, int faceUp);
extern void Ov020_QueueWait(int threshold);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int func_ov020_02201264(void);

int Ov020_ResolveRevealHiddenCards(Ov020Effect *effect) {
    int j, i;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (effect->id == 0x184d) {
            Ov020_QueueSetHandOpen(1 - effect->player, 1);
        }
        for (i = 0; i < 2; i++) {
            int player = i ^ effect->player;

            for (j = 0; j <= 10; j++) {
                if (Ov020_EffectStillFitsSlot(effect, player, j)) {
                    func_ov020_021d5e88(player, j, 1);
                }
            }
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            Ov020_QueueWait(30);
        } else {
            func_ov020_0222c5a4(func_ov020_02201264);
        }
        return 0x7f;
    case 0x7f:
        for (i = 0; i < 2; i++) {
            int player = i ^ effect->player;

            for (j = 0; j <= 10; j++) {
                if (Ov020_EffectStillFitsSlot(effect, player, j)) {
                    func_ov020_021d5e88(player, j, 0);
                }
            }
        }
        if (effect->id == 0x184d) {
            Ov020_QueueSetHandOpen(1 - effect->player, 0);
        }
        return 0;
    }
    return 0;
}
