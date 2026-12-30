typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 unk4_4 : 12;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    int unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

extern UnkState data_ov020_02280274;
extern void Ov020_BeginEventGroup(void);
extern void Ov020_EndEventGroup(void);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
extern void func_ov020_021d66d0(int player, u16 equip, u16 target);

int Ov020_ResolveKunaiWithChain(Ov020Effect *effect) {
    if (effect->effectNegated) {
        effect->sendToGrave = 1;
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80: {
        int target;

        data_ov020_02280274.unk4a4 = 0;
        Ov020_BeginEventGroup();
        if (effect->targets[2] != 2) {
            if (Ov020_IsTargetStillThere(effect, data_ov020_02280274.unk4a4, &target)) {
                int player = target & 0xff;
                int slot = ((int)(u16)target >> 8) & 0xff;

                if (func_ov020_021ca8b8(player, slot)->id != 0 &&
                        func_ov020_021ca8b8(player, slot)->unk8 == 0 && effect->player != player) {
                    Ov020_TryChangePosition(effect, player, slot, 0, 0);
                }
            }
            data_ov020_02280274.unk4a4++;
        }
        return 0x7f;
    }
    case 0x7f: {
        int target;

        if (effect->targets[2] != 1 &&
                Ov020_IsTargetStillThere(effect, data_ov020_02280274.unk4a4, &target)) {
            int player = target & 0xff;
            int slot = ((int)(u16)target >> 8) & 0xff;

            if (effect->id == func_ov020_021ca8b8(effect->player, effect->slot)->id &&
                    func_ov020_021ca8b8(player, slot)->id != 0 &&
                    func_ov020_021ca8b8(player, slot)->unkC != 0 && effect->player == player) {
                func_ov020_021d66d0(effect->player,
                        (u16)((u8)effect->player | ((u8)effect->slot << 8)), (u16)target);
                return 0x7e;
            }
        }
        effect->sendToGrave = 1;
        return 0x7e;
    }
    case 0x7e:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
