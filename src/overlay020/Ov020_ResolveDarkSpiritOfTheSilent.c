typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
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

typedef struct {
    u8 pad0[0xf98];
    u32 unkF98;
} Unk_0228104c;

typedef struct {
    int player;
    int other;
    u8 pad8[0x18];
    u32 otherSlot;
} Ov020Battle;

extern UnkState data_ov020_02280274;
extern Unk_0228104c data_ov020_0228104c;
extern Ov020Battle gOv020_Battle;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021da88c(int a, int b);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
extern void func_ov020_02238c6c(int a);

int Ov020_ResolveDarkSpiritOfTheSilent(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4A0) {
    case 0x80:
        if (effect->unk4_2) return 0;
        if (data_ov020_0228104c.unkF98 & 1) return 0;
        if (!((data_ov020_0228104c.unkF98 >> 1) & 1)) return 0;
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            int target = Ov020_GetTargetSlot(effect, 0);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);
            if (func_ov020_021ca8b8(player, slot)->unkC) {
                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x1a), (u16)slot, 1, 0);
                func_ov020_021da88c(1, 0);
            }
        }
        if (Ov020_IsTargetStillThere(effect, 1, 0)) {
            int target = Ov020_GetTargetSlot(effect, 1);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);
            if (func_ov020_021ca8b8(player, slot)->unkC) {
                if (func_ov020_021ca8b8(player, slot)->unk8) {
                    Ov020_TryChangePosition(effect, player, slot, 0, 0);
                }
                if (gOv020_Battle.otherSlot >= 5) {
                    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x19), (u16)slot, 1, 0);
                } else {
                    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x18), (u16)slot,
                            (u16)gOv020_Battle.otherSlot, (u16)gOv020_Battle.other);
                }
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        func_ov020_02238c6c(0);
        return 0;
    default:
        return 0;
    }
}
