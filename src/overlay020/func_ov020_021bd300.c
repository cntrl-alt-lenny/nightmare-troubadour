typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0;
    u16 unk2 : 4;
    u16 unk2_4 : 4;
    u16 unk2_8 : 8;
    u16 unk4;
    u16 unk6;
} Unk_022821f4;

extern Unk_022821f4 data_ov020_022821f4[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021bd8d4(int index);

void func_ov020_021bd300(void) {
    u16 index;
    u16 next;
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 11; slot++) {
            if (slot == 11 || func_ov020_021ca8b8(player, slot)->unk0 != 0) {
                index = func_ov020_021ca8b8(player, slot)->unk12;
                while (index != 0) {
                    Unk_022821f4 *node = &data_ov020_022821f4[index];

                    next = node->unk6;
                    if (node->unk2 == 4) {
                        func_ov020_021bd8d4(index);
                    } else if (node->unk2 >= 6) {
                        u16 source = node->unk0;

                        switch (func_ov020_021ca8b8(source & 0xff, (source >> 8) & 0xff)->unk0) {
                        case 0x1561:
                        case 0x1852:
                            func_ov020_021bd8d4(index);
                            break;
                        }
                    }
                    index = next;
                }
            }
        }
    }
}
