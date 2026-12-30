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

extern UnkState gOv020_Chain;
extern Unk_0228104c gOv020_Duel;
extern Ov020Battle gOv020_Battle;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueSetDuelFlag(int a, int b);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
extern void Ov020_RequestDamageStep(int a);

int Ov020_ResolveDarkSpiritOfTheSilent(Ov020Effect *effect) {
    switch (gOv020_Chain.unk4A0) {
    case 0x80:
        if (effect->unk4_2) return 0;
        if (gOv020_Duel.unkF98 & 1) return 0;
        if (!((gOv020_Duel.unkF98 >> 1) & 1)) return 0;
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            int target = Ov020_GetTargetSlot(effect, 0);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);
            if (Ov020_GetSlot(player, slot)->unkC) {
                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x1a), (u16)slot, 1, 0);
                Ov020_QueueSetDuelFlag(1, 0);
            }
        }
        if (Ov020_IsTargetStillThere(effect, 1, 0)) {
            int target = Ov020_GetTargetSlot(effect, 1);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);
            if (Ov020_GetSlot(player, slot)->unkC) {
                if (Ov020_GetSlot(player, slot)->unk8) {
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
        Ov020_RequestDamageStep(0);
        return 0;
    default:
        return 0;
    }
}
