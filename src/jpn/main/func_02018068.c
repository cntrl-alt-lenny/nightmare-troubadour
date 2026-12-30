#include "../game/main_shared.h"
typedef struct {
    unsigned int unk0_0 : 8;
    unsigned int unk0_8 : 2;
    unsigned int unk0_10 : 16;
    unsigned int unk0_26 : 6;
    unsigned short unk4[4];
} UnkEntry_02061c8c;

typedef struct {
    UnkEntry_02061c8c unk0[41];
} UnkStruct_02061c8c;

typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_02019880(void);
extern UnkStruct_02061c8c data_02060f60[];
extern int func_02018ab4(void);
extern int func_02018ad8(void);
extern int func_02012dd0(void);
extern int func_020183c0(int kind);
extern int rand(void);

void func_02018068(int arg0, int arg1, UnkStruct_02018270 *arg2, int *arg3) {
    UnkStruct_02018270 list[16];
    UnkStruct_02061c8c *table;
    int mask;
    int flags;
    int count;
    int limit;
    int total;
    int max;
    int i;
    int j;
    int value;
    int roll;

    func_02019880();
    mask = func_02018ab4();
    table = &data_02060f60[func_02018ad8()];
    flags = func_02012dd0();
    count = 0;
    *arg3 = 0;
    for (i = 0; i < 40; i++) {
        UnkEntry_02061c8c *entry = &table->unk0[i];

        if (entry->unk0_8 == arg1 && (entry->unk0_10 & mask) && (flags & entry->unk4[arg0 - 1])) {
            list[count].unk0 = i + 1;
            count++;
        }
    }
    max = arg1 == 2 ? 1 : func_020183c0(arg0);
    limit = arg1 == 2 ? 1 : rand() * (max - 2) / 0x8000 + 3;
    if (count <= limit) {
        for (i = 0; i < count; i++) {
            arg2[*arg3].unk0 = list[i].unk0;
            (*arg3)++;
        }
        return;
    }
    total = 0;
    for (i = 0; i < count; i++) {
        total += table->unk0[list[i].unk0 - 1].unk0_0;
    }
    for (i = 0; i < limit; i++) {
        j = rand() * count / 0x8000;
        for (;;) {
            value = list[j].unk0;
            roll = rand();
            if (table->unk0[value - 1].unk0_0 * 100 / total > roll * 100 / 0x8000) {
                arg2[*arg3].unk0 = value;
                (*arg3)++;
                for (; j < count - 1; j++) {
                    list[j] = list[j + 1];
                }
                count--;
                break;
            }
            j = (j + 1) % count;
        }
    }
}
