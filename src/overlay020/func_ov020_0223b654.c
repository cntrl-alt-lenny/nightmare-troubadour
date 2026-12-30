typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xa04];
    int unka04;
    u8 pada08[0x50];
    int unka58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
} Unk_02282a4c;

extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern Unk_02282a4c data_ov020_02282a4c;

extern int func_ov020_02245108(int player, int target, int slot, int a, int b);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern u32 Card_GetAttribute(int id);
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void func_ov020_021b8898(int text, int low, int high);

int func_ov020_0223b654(int player, int options) {
    int low = options & 0xff;
    int high = ((u16)options >> 8) & 0xff;
    int i;
    int j;
    int slot;
    int attribute;
    int start;
    int bit;
    int first;
    int mask;

    switch (data_ov020_0228204c.unka58) {
    case 0:
        if (gOv020_PlayerTypes[player] == 1) {
            data_ov020_0228204c.unka04 = 0;
            slot = -1;
            for (i = 0; i < 2; i++) {
                slot = func_ov020_02245108(player, 1 - player, slot, 1, 0);
                if (slot >= 0) {
                    attribute = Card_GetAttribute(func_ov020_021ca8b8(1 - player, slot)->id);
                    if (attribute > 0 && attribute < 7) {
                        bit = 1 << (attribute - 1);
                        if ((high & bit) && low) {
                            data_ov020_0228204c.unka04 |= bit;
                            high ^= bit;
                            low--;
                        }
                    }
                }
            }
            for (i = 0; i < low; i++) {
                start = Ov020_Random(6);
                for (j = 0; j < 6; j++) {
                    bit = 1 << ((j + start) % 6);
                    if (high & bit) {
                        high ^= bit;
                        data_ov020_0228204c.unka04 |= bit;
                        break;
                    }
                }
            }
        } else {
            func_ov020_021b8898(0xf2, low, high);
        }
        data_ov020_0228204c.unka58++;
        return 0;
    case 1:
        mask = data_ov020_0228204c.unka04;
        first = 1;
        while (!(mask & (1 << (first - 1)))) {
            first++;
        }
        data_ov020_02282a4c.unk6c = mask;
        data_ov020_02282a4c.unk6e = first;
        return 1;
    }
    return 1;
}
