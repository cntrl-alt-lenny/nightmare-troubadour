typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 targets[2];
} Ov020Effect;

typedef struct {
    char pad0[0x9ac];
    int unk9ac;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_CountFaceUpMonstersOfType(int player, int type);
extern int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

int Ov020_ResolveApplyCalculatedMonsterEffects(Ov020Effect *effect) {
    int i;

    for (i = 0; i < 5; i++) {
        if (Ov020_EffectStillFitsSlot(effect, effect->player, i)) {
            int value = 0;

            switch (effect->id) {
            case 0x1409:
                value = Ov020_GetSlotAttack(effect->player, i);
                if (value >= 0xffff) {
                    value = 0xffff;
                }
                break;
            case 0x153d:
                value = effect->targets[0];
                break;
            case 0x15ae:
                value = data_ov020_0228204c.unk9ac - 1;
                break;
            case 0x1882:
                value = Ov020_CountFaceUpMonstersOfType(effect->player, 11) * 200;
                break;
            }
            Ov020_TryAddSlotEffect(effect, effect->player, i, effect->id, 2, value);
        }
    }
    return 0;
}
