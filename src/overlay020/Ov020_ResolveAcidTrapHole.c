typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 1;
    u32 unk0_14 : 1;
    u32 unk0_15 : 17;
} SlotState;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 2;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[3];
    SlotState unk14;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int unk4A0;
} UnkState;

extern UnkState data_ov020_02280274;

extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern void Ov020_FlipCardByEffect(const Ov020Effect *effect, int player, int slot, int checkFlip);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern int func_ov020_0222b748(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_0222b6bc(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_0222b630(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_021ddb08(int player, u16 card);
extern void Ov020_QueueWait(int threshold);
extern void func_ov020_0222b06c(int standbyPlayer, int skip);
extern int func_ov020_021c6fc0(int player, int slot);
extern int Ov020_TryDestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveAcidTrapHole(Ov020Effect *effect) {
    int target;
    int player;
    int slot;
    int id;

    if (effect->unk4_2) {
        return 0;
    }
    target = Ov020_GetTargetSlot(effect, 0);
    player = (u8)target;
    slot = (u8)((u16)target >> 8);
    id = func_ov020_021ca8b8(player, slot)->id;
    switch (data_ov020_02280274.unk4A0) {
    case 0x80:
        if (Ov020_IsTargetStillThere(effect, 0, 0) != 0
                && func_ov020_021ca8b8(player, slot)->unk8 != 0
                && func_ov020_021ca8b8(player, slot)->unkC == 0) {
            if (id == 0x1174 || id == 0x133b) {
                Ov020_FlipCardByEffect(effect, player, slot, 0);
                {
                    SlotState state = {0};
                    Ov020Effect flipped = {0};

                    state.copy = func_ov020_021ca8b8(player, slot)->copyLow
                            + func_ov020_021ca8b8(player, slot)->copyHigh * 2;
                    state.player = player;
                    state.slot = slot;
                    state.unk0_13 = func_ov020_021ca8b8(player, slot)->unk8;
                    state.unk0_14 = func_ov020_021ca8b8(player, slot)->unkC;
                    flipped.id = id;
                    flipped.player = player;
                    flipped.slot = slot;
                    flipped.copy = func_ov020_021ca8b8(player, slot)->copyLow
                            + func_ov020_021ca8b8(player, slot)->copyHigh * 2;
                    flipped.unk2_12 = 1;
                    flipped.unk14 = state;
                    func_ov020_021ddc08(player, id, slot);
                    func_ov020_0222b748(&flipped, 0);
                    func_ov020_0222b6bc(&flipped, 0);
                    func_ov020_0222b630(&flipped, 0);
                }
            } else {
                Ov020_FlipCardByEffect(effect, player, slot, 1);
            }
            return 0x7f;
        }
        return 0;
    case 0x7f:
        func_ov020_021ddb08(player, id);
        Ov020_QueueWait(0x1e);
        func_ov020_0222b06c(-1, 0);
        return 0x7e;
    case 0x7e:
        if (func_ov020_021c6fc0(player, slot) > 2000) {
            Ov020_FlipCardByEffect(effect, player, slot, 0);
        } else {
            Ov020_TryDestroySlot(effect, player, slot);
        }
        return 1;
    }
    return 0;
}
