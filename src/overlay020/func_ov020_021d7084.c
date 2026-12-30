typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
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
    u8 pad8[0x28 - 0x8];
} Unk_0227f948;

typedef struct {
    int player;
    int other;
    u8 pad8[0x1c - 0x8];
    int slot;
    int otherSlot;
} Ov020Battle;

typedef union {
    struct {
        u32 copy : 8;
        u32 controller : 1;
        u32 slot : 4;
        u32 unk0_13 : 1;
        u32 unk0_14 : 1;
        u32 unk0_15 : 1;
        u32 unk0_16 : 1;
        u32 sourcePlayer : 1;
        u32 destination : 4;
        u32 unk0_22 : 1;
        u32 unk0_23 : 9;
    };
    u32 raw;
} SlotDepartureEvent;

extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 data_ov020_0227f9c0[];
extern Unk_0227f948 data_ov020_0227f948[];
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern int Ov020_CountActiveCards(int id);
extern int Card_IsToken(int id);
extern int func_ov020_021c491c(Unk_0227f948 *side);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_0222a378(int side, int count);
extern int Card_IsMonster(int id);
extern void func_ov020_022293e4(int side, int count);
extern void func_ov020_021d93dc(SlotDepartureEvent details, Unk_021ca8b8 *saved, int c);
extern void func_ov020_02220e5c(int event, u32 details);
extern void func_ov020_021d8318(Unk_021ca8b8 *saved, int player, int slot, int flags);

int func_ov020_021d7084(Ov020Effect *effect, int battleSide) {
    int player = battleSide == 0 ? gOv020_Battle.player : gOv020_Battle.other;
    int slot = battleSide == 0 ? gOv020_Battle.slot : gOv020_Battle.otherSlot;
    Unk_021ca8b8 *saved = &data_ov020_0227f9c0[battleSide];
    int id = saved->id;

    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (id != 0) {
        int flags = (Ov020_CountActiveCards(0x1332) ? 0x10000 : 0) + 2;
        int removed = (flags & 0x10000) > 0;
        int toGrave = !removed && Card_IsToken(id) == 0;
        int byOther = effect->player != player;
        SlotDepartureEvent event = {0};

        if (id == 0x16f8) {
            if (func_ov020_021c491c(&data_ov020_0227f948[gOv020_Battle.player ^ battleSide]) != 0) {
                toGrave = 0;
                removed = 1;
            }
        }
        event.copy = saved->player + saved->index * 2;
        event.controller = player;
        event.slot = slot;
        event.unk0_13 = saved->unk8;
        event.unk0_16 = saved->unkC;
        event.sourcePlayer = player ^ byOther;
        event.unk0_14 = 1;
        event.unk0_22 = 0;
        event.destination = toGrave ? 0xe : 0xf;
        if (byOther) {
            flags |= 1;
        }
        Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x30), (u16)((slot & 0xff) | 0xff00),
            (u16)removed, (u16)flags);
        if (toGrave) {
            func_ov020_0222a378(saved->player, 1);
            if (Card_IsMonster(id) != 0) {
                func_ov020_022293e4(saved->player, 1);
            }
        }
        func_ov020_021d93dc(event, saved, 0);
        if (Card_IsToken(id) == 0) {
            func_ov020_02220e5c(0x1b, event.raw);
        }
        func_ov020_021d8318(saved, player, slot, flags);
        return 1;
    }
    return 0;
}
