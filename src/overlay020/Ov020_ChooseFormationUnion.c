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

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u32 id : 13;
    u32 unk0_d : 19;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];

extern int Ov020_ChooseFieldTarget(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, const char *text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseFormationUnion(Ov020Effect *effect, Ov020Effect *previous) {
    char text[0x100];
    int target;

    switch (effect->targets[2]) {
    case 1:
    case 3:
        switch (data_ov020_02280274.choiceState) {
        case 0:
        case 1:
            effect->targets[2] = 1;
            if (Ov020_ChooseFieldTarget(effect, previous) != 0) {
                data_ov020_02280274.choiceState = 2;
            }
            return 0;
        case 2:
            effect->targets[2] = 3;
            if (gOv020_PlayerTypes[effect->player] == 1) {
                return func_ov020_0224e4dc(effect, previous, effect->id);
            }
            target = Ov020_GetTargetSlot(effect, 0);
            Ov020_FormatText(text, 0x45,
                    Card_GetName(func_ov020_021ca8b8((u8)target, (u8)((u16)target >> 8))->id));
            func_ov020_021b8a00(effect->player, text);
            func_ov020_0222c53c(Ov020_EffectFitsSlot);
            data_ov020_02280274.choiceState++;
            return 0;
        case 3:
            if (func_ov020_0222c4dc() != 0) {
                Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                        data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
                return 1;
            }
            data_ov020_02280274.choiceState--;
            return 0;
        }
        break;
    case 2:
        return Ov020_ChooseFieldTarget(effect, previous);
    }
    return 1;
}
