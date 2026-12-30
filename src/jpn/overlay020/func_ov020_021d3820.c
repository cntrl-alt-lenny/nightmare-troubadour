#include "../game/ov020_events.h"
#include "../game/ov020_player.h"

typedef union {
    struct {
        u32 copy : 8;
        u32 player : 1;
        u32 slot : 4;
        u32 position : 1;
        u32 faceUp : 1;
        u32 unk0_15 : 1;
        u32 unk0_16 : 16;
    } b;
    u32 bits;
} PositionPayload;

extern int Card_GetFlipKind(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void func_ov020_0221ea74(int event, u32 details);

int func_ov020_021d3820(int player, int slot, int toggleFace, int minFlipKind, int e) {
    int id = Ov020_GetSlot(player, slot)->card.id;
    int wasFaceUp, wasInAttackPosition;
    PositionPayload payload;

    if (slot >= 5) {
        return 0;
    }
    if (id != 0) {
        wasFaceUp = Ov020_GetSlot(player, slot)->faceUp;
        wasInAttackPosition = Ov020_GetSlot(player, slot)->battlePosition == 0;
        payload.b.player = player;
        payload.b.slot = slot;
        payload.b.position = wasInAttackPosition;
        payload.b.faceUp = wasFaceUp ^ toggleFace;
        payload.b.copy = Ov020_GetSlot(player, slot)->card.index * 2 +
                Ov020_GetSlot(player, slot)->card.player;
        payload.b.unk0_15 = 0;
        if (minFlipKind != 0) {
            minFlipKind = minFlipKind <= Card_GetFlipKind(id);
        }
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x33, slot, toggleFace, e);
        if (e != 0) {
            Ov020_QueueSetSlotFlag(player, slot, 0x14, 1);
        }
        if ((toggleFace == 0 && wasFaceUp != 0) || (toggleFace != 0 && wasFaceUp == 0)) {
            if (!wasInAttackPosition) {
                if (id == 0x1005) {
                    func_ov020_021de258((((unsigned int)player << 31) & 0x80000000) | 0x16200000 |
                            ((slot << 16) & 0x1f0000) | (id & 0xffff),payload.b.copy, payload.bits);
                }
            } else {
                if (id == 0x101e || id == 0x1048 || id == 0x1197) {
                    func_ov020_021de258((((unsigned int)player << 31) & 0x80000000) | 0x16200000 |
                            ((slot << 16) & 0x1f0000) | (id & 0xffff),payload.b.copy, payload.bits);
                }
            }
        }
        if (minFlipKind != 0 && toggleFace != 0 && wasFaceUp == 0 && Card_GetFlipKind(id) != 0) {
            func_ov020_021de258((((unsigned int)player << 31) & 0x80000000) | 0x16200000 |
                    ((slot << 16) & 0x1f0000) | (id & 0xffff),payload.b.copy, payload.bits);
        }
        if (toggleFace != 0 && wasFaceUp != 0) {
            func_ov020_0221ea74(9, payload.bits);
        } else {
            func_ov020_0221ea74(0xb, payload.bits);
        }
        return 1;
    }
    return 0;
}
