typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 13;
    u16 unk4_13 : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020Effect;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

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
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void func_ov020_021b8a00(int player, int text);
extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern void func_ov020_0222c53c(TargetFilter filter);
extern void func_ov020_0224e1c8(int player, int id, TargetFilter test);
extern int func_ov020_0222c4dc(void);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
extern int Ov020_FitsUnchosenSlot(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseRiryoku(Ov020Effect *effect, Ov020Effect *previous) {
    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->choiceCount = effect->unk4_13 = 0;
        if (Ov020_CountFittingSlots(effect) < 2) {
            return 1;
        }
        func_ov020_021b8a00(effect->player, 0x92);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e4dc(effect, previous, effect->id);
            data_ov020_02280274.choiceState += 2;
            return 0;
        }
        func_ov020_0222c53c(Ov020_FitsUnchosenSlot);
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
        func_ov020_021b8a00(effect->player, 0x93);
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsUnchosenSlot);
        } else {
            func_ov020_0222c53c(Ov020_FitsUnchosenSlot);
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
    case 3:
        if (func_ov020_0222c4dc() != 0) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            data_ov020_02280274.choiceState++;
            return 0;
        }
        data_ov020_02280274.choiceState--;
        return 0;
    }
    return 1;
}
