typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
} Ov020Effect;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
    u8 pad488[0x4b0 - 0x488];
    int unk4b0;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, int text);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern int Ov020_FitsAlternateSpellOrTrap(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsAlternateMonsterTarget(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsSameSideAlternateMonster(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseReplacementEffectTarget(Ov020Effect *effect, Ov020Effect *previous) {
    TargetFilter filter;
    int player;
    int slot;
    int i;
    char buffer[256];

    switch (effect->id) {
    case 0x1327:
        filter = Ov020_FitsAlternateMonsterTarget;
        break;
    case 0x140a:
        filter = Ov020_FitsSameSideAlternateMonster;
        break;
    case 0x1719:
        filter = Ov020_FitsAlternateSpellOrTrap;
        break;
    }
    switch (data_ov020_02280274.unk4b0) {
    case 0:
        Ov020_FormatText(buffer, 0x8a, Card_GetName(previous->id));
        func_ov020_021b8a00(effect->player, (int)buffer);
        data_ov020_02280274.unk484 = previous;
        if (gOv020_PlayerTypes[effect->player] == 1) {
            for (i = 0; i < 2; i++) {
                player = effect->player ^ (i == 0);
                for (slot = 0; slot <= 10; slot++) {
                    if (filter(previous, player, slot)) {
                        Ov020_AddTarget(effect, player, slot);
                        data_ov020_02280274.unk4b0 += 2;
                        return 0;
                    }
                }
            }
        } else {
            func_ov020_0222c53c(filter);
        }
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
        if (func_ov020_0222c4dc()) {
            Ov020_AddTarget(effect, data_ov020_0228204c.unka2c,
                    data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34);
            data_ov020_02280274.unk4b0++;
            return 0;
        } else {
            data_ov020_02280274.unk4b0--;
            return 0;
        }
    case 2:
        data_ov020_02280274.unk484 = effect;
        return 1;
    }
    return 0;
}
