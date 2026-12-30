typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 effectId;
    u16 kind : 4;
    u16 unk2_4 : 12;
    u16 value;
    u16 next;
} Ov020Node;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 chain;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x11a8];
    Ov020Node nodes[1];
} Unk_0228104c;

extern Unk_0228104c data_ov020_0228104c;

extern void func_ov020_021bd8d4(int index);

void func_ov020_021bd728(Unk_021ca8b8 *slot) {
    u16 index = slot->chain;

    while (index != 0) {
        u16 next = data_ov020_0228104c.nodes[index].next;

        func_ov020_021bd8d4(index);
        index = next;
    }
}
