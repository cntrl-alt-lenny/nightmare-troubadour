typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
    u16 unk4;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u8 pad0[0x590];
    u32 unk590[(0x7cc - 0x590) / 4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_021bdcc0(int player, int idx);
extern void func_ov020_021d4a08(Ov020Effect *effect, int player, u32 *card);

int Ov020_ResolveRecoverRemovedTargets(Ov020Effect *effect) {
    if (effect->choiceCount) {
        int index = func_ov020_021bdcc0(effect->player, effect->targets[effect->choiceCount - 1]);

        if (index >= 0) {
            func_ov020_021d4a08(effect, effect->player,
                    &data_ov020_0228104c[effect->player & 1].unk590[index]);
        }
        effect->choiceCount--;
        return 0x80;
    }
    return 0;
}
