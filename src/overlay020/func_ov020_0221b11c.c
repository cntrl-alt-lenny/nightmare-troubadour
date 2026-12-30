typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    u32 unkA04;
    u8 padA08[0xa2c - 0xa08];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021eea6c(Ov020Effect *effect);
extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_FindFreeSpellZone(int player);
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern int Ov020_AiPickEquipTarget(Ov020Effect *effect, int player, int excludedSlot, int unk3);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bce70(int player, int slot, int sourceId);
extern void Ov020_AddTarget(Ov020Effect *effect, int player, int slot);
extern char *Card_GetName(int id);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);

int func_ov020_0221b11c(Ov020Effect *effect) {
    char prompt[256];
    int slot;

    switch (data_ov020_02280274.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (func_ov020_021eea6c(effect)) {
            func_ov020_021b8a00(effect->player, 0x107);
            return -1;
        }
        if (Ov020_FindFreeSpellZone(effect->player) == -1) {
            return -1;
        }
        if (Ov020_CountFittingSlots(effect) == 0) {
            return -1;
        }
        data_ov020_02280274.choiceState++;
        return 0;
    case 1:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            slot = Ov020_AiPickEquipTarget(effect, 1 - effect->player, -1, 1);
            if (slot < 0) {
                return -1;
            }
            if (func_ov020_021ca8b8(1 - effect->player, slot)->unk0 == 0x13c3) {
                return -1;
            }
            if (func_ov020_021bce70(1 - effect->player, slot, 0x1660)) {
                return -1;
            }
            Ov020_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        Ov020_FormatText(prompt, 0x42, Card_GetName(effect->id));
        Ov020_AskYesNo((int)prompt);
        data_ov020_02280274.choiceState++;
        return 0;
    case 2:
        if (data_ov020_0228204c.unkA04 == 0) {
            return -1;
        }
        func_ov020_0222c53c(Ov020_EffectFitsSlot);
        data_ov020_02280274.choiceState++;
        return 0;
    case 3:
        if (func_ov020_0222c4dc() == 0) {
            data_ov020_02280274.choiceState = 1;
            return 0;
        }
        Ov020_AddTarget(effect, data_ov020_0228204c.unkA2C,
                data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
        data_ov020_02280274.choiceState++;
        return 0;
    }
    return 1;
}
