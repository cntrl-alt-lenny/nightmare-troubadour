typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9E8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c4a40(int a, int b, u32 c);
/* Empty list: the definition takes three parameters, but this caller passes a fourth (2). */
extern int func_ov020_021bc208(int player, int slot, int effectId, int value);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int func_ov020_02237abc(int player) {
    while (data_ov020_0228204c.unk9E8 <= 4) {
        int slot = data_ov020_0228204c.unk9E8;
        int id = func_ov020_021ca8b8(player, slot)->id;
        if (func_ov020_021c4a40(player, slot, 0x13b2) != 0
                && func_ov020_021bc208(player, slot, 0x13b2, 2) != 0) {
            func_ov020_021ddc08(player, id, slot);
            Ov020_QueueAddSlotEffect(player, slot, id, 3, 1);
            data_ov020_0228204c.unk9E8++;
            return 0;
        }
        data_ov020_0228204c.unk9E8++;
    }
    return 1;
}
