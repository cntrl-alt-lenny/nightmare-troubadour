typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 unk4_13 : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020Effect;

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u8 pad0[0x4b0];
    int unk4b0;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void func_ov020_021b8a00(int player, const char *text);
extern void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test);
extern void func_ov020_0222c508(Ov020SlotTest test);
extern int func_ov020_0222c4dc(void);
extern void func_ov020_021d45ec(int player, int area);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern int func_ov020_0221a7ac(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseGroundCollapse(Ov020Effect *effect) {
    char text[0x100];
    int player;
    int slot;

    switch (data_ov020_02280274.unk4b0) {
    case 0:
        effect->choiceCount = effect->unk4_13 = 0;
        /* a small number in place of the format is a text id */
        Ov020_FormatDialogNumber(text, (const char *)0x9b, 2);
        func_ov020_021b8a00(effect->player, text);
        /* fall through */
    case 2:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, func_ov020_0221a7ac);
        } else {
            func_ov020_0222c508(func_ov020_0221a7ac);
        }
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
    case 3:
        if (func_ov020_0222c4dc() != 0) {
            player = data_ov020_0228204c.unka2c;
            slot = data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34;
            func_ov020_021d45ec(player, slot);
            Ov020_AppendEffectChoice(effect, (u8)player | ((u8)slot << 8));
            data_ov020_02280274.unk4b0++;
            return 0;
        }
        data_ov020_02280274.unk4b0--;
        return 0;
    default:
        return 1;
    }
}
