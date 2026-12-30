#include "game/ov020_duel.h"
#include "game/ov020_player_fields.h"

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

extern u32 Card_GetType(int id);
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);
extern int Card_IsToken(int id);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_0222a378(int side, int count);
extern int Card_IsMonster(int id);
extern void func_ov020_022293e4(int side, int count);
extern void func_ov020_021d93dc(SlotDepartureEvent details, Ov020Slot *saved, int c);
extern void func_ov020_02220e5c(int event, u32 details);
extern void func_ov020_021d8318(Ov020Slot *saved, int player, int slot, int flags);

int func_ov020_021d7d60(int player, int slot, int kind, int flags, int sourceId) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (Card_GetType(sourceId) == 0x16) {
        if (Ov020_IsUnaffectedBySpell(player, slot, (flags & 1) > 0) != 0) {
            return 0;
        }
    }
    if (kind != 0xe && kind != 0xf && ((Ov020_GetSlot(player, slot)->flags >> 2) & 1) != 0 &&
        sourceId != 0x14fb) {
        return 0;
    }
    if (id != 0 && (gOv020_Duel.leavingSlots & (1 << (slot + player * 16))) == 0) {
        Ov020Slot *card = Ov020_GetSlot(player, slot);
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
            if (Ov020_IsCardActiveAt(player, slot, 0x16f8) != 0) {
                kind = 0xf;
                toGrave = 0;
            }
        }
        event.copy = Ov020_GetSlot(player, slot)->card.player + Ov020_GetSlot(player, slot)->card.index * 2;
        event.controller = player;
        event.slot = slot;
        event.unk0_13 = Ov020_GetSlot(player, slot)->battlePosition;
        event.unk0_16 = Ov020_GetSlot(player, slot)->faceUp;
        event.sourcePlayer = player ^ byOther;
        event.unk0_14 = unk2;
        event.unk0_22 = unk8 == 0;
        event.destination = kind;
        gOv020_Duel.leavingSlots |= 1 << (slot + player * 16);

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
            int side = ((flags & 0x20000) > 0) ^ Ov020_GetSlot(player, slot)->card.player;
            int index = 0;

            switch (kind) {
            case 0xb:
                index = gOv020_HandCounts[side & 1].value;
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
            func_ov020_0222a378(card->card.player, 1);
            if (slot <= 4 && Card_IsMonster(id) != 0) {
                func_ov020_022293e4(card->card.player, 1);
            }
        }
        if (kind > 0xa) {
            func_ov020_021d93dc(event, Ov020_GetSlot(player, slot), flags + (sourceId ? 0x40000 : 0));
            if (Card_IsToken(id) == 0) {
                func_ov020_02220e5c(0x1b, event.raw);
            }
        }
        func_ov020_021d8318(Ov020_GetSlot(player, slot), player, slot, flags);
        return 1;
    }
    return 0;
}
