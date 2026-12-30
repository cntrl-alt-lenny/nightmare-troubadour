typedef struct {
    int unk0;
    int unk4;
    char pad8[0x18];
    unsigned short unk20;
    unsigned short unk22;
} Slot;

typedef struct {
    char pad0[0x10];
    unsigned int unk10;
    char pad14[7];
    unsigned char unk1b;
} Block;

extern Slot data_021ac2bc[];

Slot *func_020315ec(Block *block) {
    int count;
    Slot *slot = data_021ac2bc;
    int i;
    int used;

    if (((block->unk10 >> 20) & 0xf) == 0xc) {
        slot += 8;
        count = 2;
    } else {
        count = 8;
        if (block->unk1b != 2) {
            used = 0;
            for (i = count; i > 0; i--) {
                if (slot->unk4 != 0 && slot->unk20 != 2) {
                    used++;
                }
                slot++;
            }
            if (used >= 2) {
                return 0;
            }
            slot = data_021ac2bc;
        }
    }
    do {
        if (slot->unk4 == 0) {
            return slot;
        }
        slot++;
        count--;
    } while (count > 0);
    return 0;
}
