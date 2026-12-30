typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u8 pad6[0x12];
} Ov020Effect;

typedef struct {
    Ov020Effect pending[32];
    u8 pad300[0x188];
    u32 pendingCount;
} UnkState;

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
} Unk_02280674;

extern UnkState data_ov020_02280274;
extern Ov020Effect data_ov020_02280574[];
extern Unk_02280674 data_ov020_02280674;

int func_ov020_0222b4fc(u32 player, u32 slot, u32 copy) {
    int i = 0;
    Ov020Effect *link;
    int linkCount = data_ov020_02280674.unk80;
    Ov020Effect *pending;
    u32 pendingCount;
    u32 j;

    if (linkCount > 0) {
        link = data_ov020_02280574;
        do {
            if (link->player == player && link->slot == slot && link->copy == copy) {
                return 1;
            }
            i++;
            link++;
        } while (i < linkCount);
    }
    pending = data_ov020_02280274.pending;
    pendingCount = data_ov020_02280274.pendingCount;
    for (j = 0; j < pendingCount; j++, pending++) {
        if (pending->player == player && pending->slot == slot && pending->copy == copy) {
            return 1;
        }
    }
    return 0;
}
