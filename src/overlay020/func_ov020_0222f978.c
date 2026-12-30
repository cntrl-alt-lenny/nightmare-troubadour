typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    int unk4;
    int unk8;
    int unkC;
    u8 pad10[0x18 - 0x10];
} Unk_021ca8b8;

typedef struct {
    int player;
    int slot;
    int unk8;
    int unkC;
    int id;
    u8 pad14[0x1c - 0x14];
    int unk1C;
    u8 pad20[0x28 - 0x20];
} Unk_0227f948;

typedef struct {
    u32 amount;
    int source;
    int slot;
    int target;
    int targetSlot;
} Unk_0227f998;

typedef struct {
    int player;
    int other;
    int unk8;
    u8 padC[0x14 - 0xc];
    int unk14;
    u8 pad18[0x1c - 0x18];
    int slot;
    int otherSlot;
    u8 pad24[0x78 - 0x24];
    Unk_0227f998 damage[2];
    Unk_021ca8b8 saved[2];
} Ov020Battle;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
    u8 pad9b4[0x9b8 - 0x9b4];
    int unk9b8;
    u8 pad9bc[0x9f0 - 0x9bc];
    int unk9f0;
} Unk_0228204c;

typedef union {
    struct {
        u32 amount : 16;
        u32 source : 1;
        u32 slot : 4;
        u32 target : 1;
        u32 targetSlot : 4;
        u32 unk0_26 : 6;
    } bits;
    u32 raw;
} DamageEvent;

extern Unk_0227f948 data_ov020_0227f948[];
extern Unk_0228204c data_ov020_0228204c;
extern Ov020Battle gOv020_Battle;
extern Unk_0227f998 data_ov020_0227f998[];

extern void Ov020_BeginEventGroup(void);
extern void func_ov020_02220e5c(int event, u32 details);
extern void Ov020_EndEventGroup(void);
extern int func_ov020_021c491c(Unk_0227f948 *side);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int func_ov020_021d7084(Ov020Effect *effect, int battleSide);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_021dcd70(Unk_0227f998 *damage);
extern int func_ov020_0222a5f4(void);

int func_ov020_0222f978(int player) {
    int other = gOv020_Battle.other;
    Unk_0227f948 *attacker = &data_ov020_0227f948[player];
    Unk_0227f948 *target = &data_ov020_0227f948[1 - player];
    int i;

    switch (data_ov020_0228204c.unk9f0) {
    case 0:
        if (gOv020_Battle.unk14 == 0) {
            DamageEvent event;

            Ov020_BeginEventGroup();
            for (i = 0; i < 2; i++) {
                u32 amount = gOv020_Battle.damage[i].amount;

                if (amount != 0) {
                    if (amount > 0xffff) {
                        amount = 0xffff;
                    }
                    event.bits.amount = amount;
                    event.bits.source = gOv020_Battle.damage[i].source;
                    event.bits.slot = gOv020_Battle.damage[i].slot;
                    event.bits.target = gOv020_Battle.damage[i].target;
                    event.bits.targetSlot = gOv020_Battle.damage[i].targetSlot;
                    func_ov020_02220e5c(0xe, event.raw);
                }
            }
            Ov020_EndEventGroup();
        }
        data_ov020_0228204c.unk9f0++;
        return 0;
    case 1:
        if (func_ov020_021c491c(attacker) != 0) {
            switch (attacker->id) {
            case 0x12ac:
                Ov020_QueueRemoveSlotEffect(player, gOv020_Battle.slot, 0x12ac, 1);
                break;
            case 0x13cb:
                if (gOv020_Battle.unk8 == 0 && data_ov020_0228204c.unk9b0 == player &&
                        data_ov020_0228204c.unk9b8 == 3 && target->unk1C == 0) {
                    func_ov020_021ddc08(player, (u16)attacker->id, gOv020_Battle.slot);
                    Ov020_QueueAddSlotEffect(other, gOv020_Battle.otherSlot, (u16)attacker->id, 2, 0);
                }
                break;
            }
        }
        if (gOv020_Battle.unk8 == 0 && func_ov020_021c491c(target) != 0) {
            switch (target->id) {
            case 0x129a:
                if (target->unk8 == 0 && player != other) {
                    if (target->unk1C != 0) {
                        Ov020Effect request = {0};

                        request.id = target->id;
                        request.player = (u16)other;
                        func_ov020_021d7084(&request, 1);
                    } else {
                        Ov020_DestroySlotBySourceId(other, gOv020_Battle.otherSlot, 0, 0);
                    }
                }
                break;
            }
        }
        data_ov020_0228204c.unk9f0++;
        return 0;
    case 2:
        Ov020_BeginEventGroup();
        if (target->unk1C != 0 && player != other && gOv020_Battle.saved[1].id != 0) {
            switch (attacker->id) {
            case 0x13b1:
            case 0x16cb:
                func_ov020_021e04ec(((player << 31) & 0x80000000) | 0x1e200000 |
                        ((gOv020_Battle.slot << 16) & 0x1f0000) | (attacker->id & 0xffff),
                        (u16)attacker->unkC, 0);
                break;
            }
        }
        if (attacker->unk1C != 0 && player != other && gOv020_Battle.saved[0].id != 0 &&
                target->id == 0x13b1) {
            func_ov020_021e04ec(((other << 31) & 0x80000000) | 0x1e200000 |
                    ((gOv020_Battle.otherSlot << 16) & 0x1f0000) | (target->id & 0xffff),
                    (u16)target->unkC, 0);
        }
        for (i = 0; i < 2; i++) {
            func_ov020_021dcd70(&data_ov020_0227f998[i]);
        }
        Ov020_EndEventGroup();
        data_ov020_0228204c.unk9f0++;
        return 0;
    case 3:
        func_ov020_0222a5f4();
        data_ov020_0228204c.unk9f0++;
        return 0;
    }
    return 1;
}
