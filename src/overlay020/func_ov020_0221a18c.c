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
    u8 pad0[0xa04];
    int unkA04;
    u8 padA08[0x24];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_AskYesNo(int text);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0224e1c8(int player, int id, int (*filter)(Ov020Effect *effect, int player, int slot));
extern void func_ov020_0222c53c(int (*filter)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);

int func_ov020_0221a18c(Ov020Effect *effect, int unused) {
    switch (data_ov020_02280274.unk4b0) {
    case 0:
        effect->choiceCount = effect->targetCount = 0;
        if (Ov020_CountFittingSlots(effect) == 0) {
            return -1;
        }
        switch (effect->id) {
        case 0x140a:
        case 0x148a:
            func_ov020_021b8a00(effect->player, 0xf);
            data_ov020_0228204c.unkA04 = 1;
            break;
        case 0x1476:
            if (gOv020_PlayerTypes[effect->player] == 1) {
                data_ov020_0228204c.unkA04 = 1;
            } else {
                Ov020_AskYesNo(0xe2);
            }
            break;
        }
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
        if (data_ov020_0228204c.unkA04 == 0) {
            return -1;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_EffectFitsSlot);
        } else {
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
        }
        data_ov020_02280274.unk4b0++;
        return 0;
    case 2:
        if (func_ov020_0222c4dc() == 0) {
            data_ov020_02280274.unk4b0 = 0;
            return 0;
        }
        Ov020_AddTarget(effect, data_ov020_0228204c.unkA2C,
                data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
        data_ov020_02280274.unk4b0++;
        return 0;
    default:
        return 1;
    }
}
