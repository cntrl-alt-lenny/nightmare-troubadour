typedef struct {
    unsigned short unk0;
    unsigned short unk2;
    unsigned short unk4;
    unsigned short unk6;
    unsigned char pad8[2];
    unsigned short unka;
    unsigned char padc[6];
    unsigned short unk12;
    unsigned char pad14[8];
} UnkStruct_0206130c;

extern UnkStruct_0206130c data_0206130c[];
extern void *func_02019a88(void);
extern int func_02019048(int id);

int func_02018640(int id) {
    UnkStruct_0206130c *info;
    int value;
    int sum;

    func_02019a88();
    info = &data_0206130c[id - 1];
    value = func_02019048(id);
    sum = 0;
    if (id == 0 || id >= 0x29) {
        return 0;
    }
    if (value < 0) {
        value = 0;
    }
    sum += info->unk0;
    if (sum > value || sum >= info->unka) {
        return 1;
    }
    sum += info->unk2;
    if (sum > value || sum >= info->unka) {
        return 2;
    }
    sum += info->unk4;
    if (sum > value || sum >= info->unka) {
        return 3;
    }
    sum += info->unk6;
    if (sum > value || sum >= info->unka) {
        return 4;
    }
    return 5;
}
