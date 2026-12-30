typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    int unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xf9c];
    u32 unkF9C;
} Unk_0228104c;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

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

extern Unk_0228104c data_ov020_0228104c;
extern UnkCount data_ov020_02281058[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern u32 Card_GetType(int id);
extern int func_ov020_021c0420(int a, int b, int c);
extern int Card_IsToken(int id);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_0222a378(int side, int count);
extern int Card_IsMonster(int id);
extern void func_ov020_022293e4(int side, int count);
extern void func_ov020_021d93dc(SlotDepartureEvent details, Unk_021ca8b8 *saved, int c);
extern void func_ov020_02220e5c(int event, u32 details);
extern void func_ov020_021d8318(Unk_021ca8b8 *saved, int player, int slot, int flags);

int func_ov020_021d7d60(int player, int slot, int kind, int flags, int sourceId) {
    int id = func_ov020_021ca8b8(player, slot)->id;

    if (Card_GetType(sourceId) == 0x16) {
        if (func_ov020_021c0420(player, slot, (flags & 1) > 0) != 0) {
            return 0;
        }
    }
    if (kind != 0xe && kind != 0xf && ((func_ov020_021ca8b8(player, slot)->unk14 >> 2) & 1) != 0 &&
        sourceId != 0x14fb) {
        return 0;
    }
    if (id != 0 && (data_ov020_0228104c.unkF9C & (1 << (slot + player * 16))) == 0) {
        Unk_021ca8b8 *card = func_ov020_021ca8b8(player, slot);
        int byOther = (flags & 1) ? 1 : 0;
        int unk8 = (flags & 8) == 0;
        int toGrave = kind == 0xe && Card_IsToken(id) == 0;
        int unk2 = (flags & 2) ? 1 : 0;
        SlotDepartureEvent event = {0};

        if (kind == 0xe && (flags & 0x10000)) {
            toGrave = 0;
            kind = 0xf;
        }
        if (unk8 && kind > 0xa) {
            if (func_ov020_021c4a40(player, slot, 0x16f8) != 0) {
                kind = 0xf;
                toGrave = 0;
            }
        }
        event.copy = func_ov020_021ca8b8(player, slot)->player + func_ov020_021ca8b8(player, slot)->index * 2;
        event.controller = player;
        event.slot = slot;
        event.unk0_13 = func_ov020_021ca8b8(player, slot)->unk8;
        event.unk0_16 = func_ov020_021ca8b8(player, slot)->unkC;
        event.sourcePlayer = player ^ byOther;
        event.unk0_14 = unk2;
        event.unk0_22 = unk8 == 0;
        event.destination = kind;
        data_ov020_0228104c.unkF9C |= 1 << (slot + player * 16);

        if (flags & 0x1000) {
            Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x44), (u16)slot, (u16)(toGrave == 0), 0);
        } else if (unk2) {
            Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x30), (u16)slot, (u16)(toGrave == 0), (u16)flags);
        } else if (kind <= 0xa) {
            int swap = (flags & 0x20000) > 0;

            Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x3c), (u16)((player & 0xff) | ((slot & 0xff) << 8)),
                (u16)(((player ^ swap) & 0xff) |((kind & 0xff) << 8)), 0);
        } else if (Card_IsToken(id) != 0) {
            Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x30), (u16)slot, 0, 0);
        } else if (kind == 0xf) {
            Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x32), (u16)(slot & 0xff), (u16)flags, 0);
        } else {
            int side = ((flags & 0x20000) > 0) ^ func_ov020_021ca8b8(player, slot)->player;
            int index = 0;

            switch (kind) {
            case 0xb:
                index = data_ov020_02281058[side & 1].unk0;
                break;
            case 0xc:
                index = 1;
                break;
            case 0xd:
                index = 0;
                break;
            case 0xe:
                index = 1;
                break;
            }
            Ov020_QueueCommand(0x3f, (u16)((player & 1) | ((slot & 0x1f) << 1)),
                (u16)((side & 1) | ((kind & 0x1f) << 1) | ((index & 0xff) << 6)), (u16)flags);
        }
        if (toGrave) {
            func_ov020_0222a378(card->player, 1);
            if (slot <= 4 && Card_IsMonster(id) != 0) {
                func_ov020_022293e4(card->player, 1);
            }
        }
        if (kind > 0xa) {
            func_ov020_021d93dc(event, func_ov020_021ca8b8(player, slot), flags + (sourceId ? 0x40000 : 0));
            if (Card_IsToken(id) == 0) {
                func_ov020_02220e5c(0x1b, event.raw);
            }
        }
        func_ov020_021d8318(func_ov020_021ca8b8(player, slot), player, slot, flags);
        return 1;
    }
    return 0;
}
