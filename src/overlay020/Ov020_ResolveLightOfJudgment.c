typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u32 count;
    u8 pad4[0x7cc - 0x4];
} UnkCount;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord unk158[80];
    u8 pad298[0x7cc - 0x298];
} UnkPlayer;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int selectedPlayer;
    int selectedArea;
    int selectedIndex;
} Unk_0228204c;

typedef int (*TargetFilter)(int player, int area, int index);

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern void func_ov020_021d4d9c(int player, Ov020CardWord *card, int a);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);
extern int func_ov020_0220f97c(int player, int area, int index);

int Ov020_ResolveLightOfJudgment(Ov020Effect *effect) {
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (data_ov020_02281058[(1 - effect->player) & 1].count == 0) {
            if (Ov020_CountFittingSlots(effect) == 0) {
                return 0;
            }
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224dcf4(effect->player, effect->id, func_ov020_0220f97c);
        } else {
            func_ov020_021b8a00(effect->player, 0x3a);
            func_ov020_0222c5a4(func_ov020_0220f97c);
        }
        return 0x7f;
    case 0x7f:
        if (func_ov020_0222c4dc() != 0) {
            if (data_ov020_0228204c.selectedArea == 11) {
                func_ov020_021d4d9c(1 - effect->player,
                        &data_ov020_0228104c[(1 - effect->player) & 1]
                            .unk158[data_ov020_0228204c.selectedIndex], 1);
            } else {
                Ov020_SendSlotToGrave(effect, data_ov020_0228204c.selectedPlayer,
                        data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            }
            return 0;
        }
        return 0x80;
    }
    return 0;
}
