typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int player;
    int slot;
    int unk8;
    int unkC;
    u32 id;
    u8 pad14[0x1c - 0x14];
    int unk1C;
    u8 pad20[0x28 - 0x20];
} Unk_0227f948;

typedef struct {
    int player;
    int other;
    int unk8;
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
    int unk24;
} Ov020Battle;

typedef struct {
    u8 pad0[0x9f0];
    int unk9f0;
} Unk_0228204c;

typedef union {
    u32 raw;
    struct {
        u32 copy : 8;
        u32 player : 1;
        u32 slot : 4;
        u32 unk0_13 : 1;
        u32 unk0_14 : 1;
        u32 unk0_15 : 1;
        u32 unk0_16 : 16;
    } bits;
} FlipEvent;

#define AFTER_DAMAGE_EVENT(player, slot, id) \
    ((((player) << 31) & 0x80000000) | 0x2a200000 | (((slot) << 16) & 0x1f0000) | ((id) & 0xffff))

extern Unk_0227f948 data_ov020_0227f948[];
extern Ov020Battle gOv020_Battle;
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int func_ov020_021c491c(Unk_0227f948 *side);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021c6c50(int player, int slot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int func_0202b314(int id);
extern int func_ov020_021eef38(u32 packed, int copy, int value);

int func_ov020_0222f3e4(int player) {
    int other = gOv020_Battle.other;
    Unk_0227f948 *attacker = &data_ov020_0227f948[player];
    Unk_0227f948 *target = &data_ov020_0227f948[1 - player];
    u32 event;
    int trigger;
    FlipEvent flip;

    if (gOv020_Battle.unk8 != 0) {
        return 1;
    }

    switch (data_ov020_0228204c.unk9f0) {
    case 0:
        event = AFTER_DAMAGE_EVENT(other, gOv020_Battle.otherSlot, target->id);
        if (target->id == 0x1770 && gOv020_Battle.unk24 != 0) {
            func_ov020_021e04ec(event, (u16)target->unkC, 0);
        }
        data_ov020_0228204c.unk9f0++;
        return 0;
    case 1:
        event = AFTER_DAMAGE_EVENT(player, gOv020_Battle.slot, attacker->id);
        trigger = 0;
        switch (attacker->id) {
        case 0x10a6:
            trigger = 1;
            break;
        case 0x112f:
        case 0x1135:
            if (func_ov020_021c491c(attacker) != 0) {
                func_ov020_021ddc08(player, (u16)attacker->id, gOv020_Battle.slot);
                Ov020_QueueCommand((u16)((other ? 0x8000 : 0) | 0x45),
                        (u16)gOv020_Battle.otherSlot, 5, 0);
            }
            break;
        case 0x172c:
            trigger = attacker->unk1C != 0 && player != other;
            break;
        case 0x1657:
            if (player != other) {
                trigger = 1;
            }
            break;
        }
        if (trigger) {
            func_ov020_021e04ec(event, (u16)attacker->unkC, 0);
        }

        event = AFTER_DAMAGE_EVENT(other, gOv020_Battle.otherSlot, target->id);
        trigger = 0;
        switch (target->id) {
        case 0x1130:
            if (func_ov020_021c491c(target) != 0 &&
                    func_ov020_021c6c50(player, gOv020_Battle.slot) != 7) {
                func_ov020_021ddc08(other, (u16)target->id, gOv020_Battle.otherSlot);
                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x45),
                        (u16)gOv020_Battle.slot, 3, 0);
            }
            break;
        case 0x1208:
            if (func_ov020_021c491c(target) != 0 &&
                    func_ov020_021c6c50(player, gOv020_Battle.slot) != 2) {
                func_ov020_021ddc08(other, (u16)target->id, gOv020_Battle.otherSlot);
                Ov020_QueueAddSlotEffect(gOv020_Battle.player, gOv020_Battle.slot,
                        (u16)target->id, 0x21, 0);
            }
            break;
        case 0x13b1:
            trigger = attacker->unk1C != 0 && player != other;
            break;
        case 0x172c:
            trigger = target->unk1C != 0 && player != other;
            break;
        case 0x1657:
            if (player != other) {
                trigger = 1;
            }
            break;
        case 0x10a6:
        case 0x1310:
        case 0x14f1:
        case 0x16bf:
            trigger = 1;
            break;
        }
        if (trigger) {
            func_ov020_021e04ec(event, (u16)target->unkC, 0);
        }
        if (gOv020_Battle.unk24 != 0 && func_0202b314(gOv020_Battle.unk24) != 0) {
            flip.bits.copy = target->unkC;
            flip.bits.player = other;
            flip.bits.slot = target->slot;
            flip.bits.unk0_14 = 1;
            flip.bits.unk0_13 = target->unk8;
            flip.bits.unk0_15 = 0;
            if (func_ov020_021eef38(event, flip.bits.copy, flip.raw) != 0) {
                Ov020_QueueCommand((u16)((other ? 0x8000 : 0) | 0x5f),
                        (u16)gOv020_Battle.unk24, 1, 0);
                func_ov020_021e04ec(event, (u16)target->unkC, flip.raw);
            }
        }
        return 1;
    }
    return 1;
}
