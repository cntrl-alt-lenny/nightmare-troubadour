typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    Unk_Card card;
    u8 pad4[8];
    int unkc;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern void Ov020_QueueRemoveSlotLinkBySource(int player, int slot, int source, int all);

void func_ov020_021d5884(int from, int to) {
    int player = from & 0xff;
    int slot = (from >> 8) & 0xff;
    int equipped;

    if (player == (to & 0xff)) {
        return;
    }
    if (func_ov020_021ca8b8(player, slot)->unkc == 0) {
        return;
    }
    if (func_ov020_021ca8b8(player, slot)->card.id != 0x14ac) {
        return;
    }
    equipped = Ov020_GetEquippedSlot(player, slot);
    if (equipped == 0xffff) {
        return;
    }
    Ov020_QueueRemoveSlotLinkBySource(equipped & 0xff, ((u16)equipped >> 8) & 0xff,
            (u16)((u8)player | ((u8)slot << 8)), 1);
}
