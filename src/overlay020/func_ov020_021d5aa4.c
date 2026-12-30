typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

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

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202b314(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_02220e5c(int event, u32 details);

int func_ov020_021d5aa4(int player, int slot, int toggleFace, int minFlipKind, int e) {
    int id = func_ov020_021ca8b8(player, slot)->id;
    int wasFaceUp, wasInAttackPosition;
    PositionPayload payload;

    if (slot >= 5) {
        return 0;
    }
    if (id != 0) {
        wasFaceUp = func_ov020_021ca8b8(player, slot)->unkC;
        wasInAttackPosition = func_ov020_021ca8b8(player, slot)->unk8 == 0;
        payload.b.player = player;
        payload.b.slot = slot;
        payload.b.position = wasInAttackPosition;
        payload.b.faceUp = wasFaceUp ^ toggleFace;
        payload.b.copy = func_ov020_021ca8b8(player, slot)->index * 2 +
                func_ov020_021ca8b8(player, slot)->player;
        payload.b.unk0_15 = 0;
        if (minFlipKind != 0) {
            minFlipKind = minFlipKind <= func_0202b314(id);
        }
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x33, slot, toggleFace, e);
        if (e != 0) {
            func_ov020_021da788(player, slot, 0x14, 1);
        }
        if ((toggleFace == 0 && wasFaceUp != 0) || (toggleFace != 0 && wasFaceUp == 0)) {
            if (!wasInAttackPosition) {
                if (id == 0x1005) {
                    func_ov020_021e04ec(((player << 31) & 0x80000000) | 0x16200000 |
                            ((slot << 16) & 0x1f0000) | (id & 0xffff),payload.b.copy, payload.bits);
                }
            } else {
                if (id == 0x101e || id == 0x1048 || id == 0x1197) {
                    func_ov020_021e04ec(((player << 31) & 0x80000000) | 0x16200000 |
                            ((slot << 16) & 0x1f0000) | (id & 0xffff),payload.b.copy, payload.bits);
                }
            }
        }
        if (minFlipKind != 0 && toggleFace != 0 && wasFaceUp == 0 && func_0202b314(id) != 0) {
            func_ov020_021e04ec(((player << 31) & 0x80000000) | 0x16200000 |
                    ((slot << 16) & 0x1f0000) | (id & 0xffff),payload.b.copy, payload.bits);
        }
        if (toggleFace != 0 && wasFaceUp != 0) {
            func_ov020_02220e5c(9, payload.bits);
        } else {
            func_ov020_02220e5c(0xb, payload.bits);
        }
        return 1;
    }
    return 0;
}
