typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 13;
    u32 unk0_26 : 6;
} UnkCard;

extern UnkCard data_ov020_0227e068[];

extern u32 Card_GetAttribute(int id);

int func_ov020_02222138(int id, int idx) {
    if (id == data_ov020_0227e068[idx].unk0_13) {
        return 1;
    }
    switch (id) {
    case 0x1698:
        return Card_GetAttribute(data_ov020_0227e068[idx].unk0_0) == 2;
    case 0x1716:
        if (data_ov020_0227e068[idx].unk0_0 == 0x18c7) {
            return 1;
        }
        return Card_GetAttribute(data_ov020_0227e068[idx].unk0_0) == 5;
    }
    return 0;
}
