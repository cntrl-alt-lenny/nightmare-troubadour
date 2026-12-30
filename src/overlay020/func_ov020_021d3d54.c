typedef unsigned short u16;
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
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202a7f8(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021bdaa4(int player, int slot);

void func_ov020_021d3d54(int player, int slot, int increment) {
    if (func_0202a7f8(func_ov020_021ca8b8(player, slot)->card.id) == 0) {
        return;
    }
    if (increment != 0) {
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x3a, slot, 1, 0);
        return;
    }
    if (func_ov020_021bdaa4(player, slot) == 0) {
        return;
    }
    Ov020_QueueCommand((player ? 0x8000 : 0) | 0x3a, slot, 0, 0);
}
