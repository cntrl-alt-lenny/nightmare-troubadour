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
    u32 unk0_d : 19;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4b0];
    int choiceState;
} UnkState;

extern UnkState data_ov020_02280274;

extern int Ov020_ChooseEquipTarget(Ov020Effect *effect, Ov020Effect *previous);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsToken(int id);
extern int func_ov020_021be910(int player, int slot);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void func_ov020_021d3e44(int player, int slot, int value);

int Ov020_ChooseSwordOfTheSoulEater(Ov020Effect *effect, Ov020Effect *previous) {
    int slot;
    int count;
    int target;
    int targetSlot;

    if (data_ov020_02280274.choiceState != 10) {
        if (Ov020_ChooseEquipTarget(effect, previous) != 0) {
            data_ov020_02280274.choiceState = 10;
        }
        return 0;
    }
    target = Ov020_GetTargetSlot(effect, 0);
    targetSlot = (u8)((u16)target >> 8);
    count = 0;
    for (slot = 0; slot <= 4; slot++) {
        int id = func_ov020_021ca8b8(effect->player, slot)->id;

        if (slot != targetSlot && id != 0 && Card_IsToken(id) == 0 &&
                func_ov020_021be910(effect->player, slot) != 0 &&
                Ov020_IsSlotUnaffectedByEffect(effect, effect->player, slot) == 0) {
            Ov020_TributeOwnSlot(effect->player, slot);
            count++;
        }
    }
    func_ov020_021d3e44(effect->player, effect->slot, count);
    return 1;
}
