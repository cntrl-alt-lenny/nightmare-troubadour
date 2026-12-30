#include "../game/main_shared.h"
#include "../game/save.h"

extern Main_02019a88 *func_020198c8(void);
extern void func_02027be8(int language);
extern int func_02027430(int id);
extern int func_02013a84(int id);
extern int func_02018b20(void);
extern unsigned char func_02007628(int id);
extern void func_02027a2c(void);
extern int rand(void);

int func_020137c4(int id) {
    int first[5];
    int pairs[5];
    int second[5];
    Main_020192dc *a = &func_020198c8()->unk3c0;
    UnkStruct_0206176c *entry = func_020198ec(id);
    int firstCount = 0;
    int pairCount = 0;
    int secondCount = 0;
    int usePair = 0;
    u32 i;

    func_02027be8(gSave.language);
    for (i = 0; i < 5; i++) {
        int card = entry->unk0[i];

        if (card != 0) {
            int left = func_02027430(card) - func_02013a84(card);

            if (left > 0) {
                first[firstCount++] = i;
            }
        }
        if (entry->unka[i] != 0) {
            second[secondCount++] = i;
        }
    }
    if (func_02018b20() >= 10) {
        for (i = 0; i < 3; i++) {
            int card = entry->unk14[i].unk0;
            int left = func_02027430(card) - func_02013a84(card);

            if (left > 0) {
                int usable = 1;

                switch (entry->unk14[i].unk2) {
                case 0x1386:
                    usable = func_02007628(id) & 2 ? usable : 0;
                    break;
                case 0x1387:
                    usable = func_02007628(id) & 1 ? usable : 0;
                    break;
                case 0x1388:
                    usable = func_02007628(id) & 4 ? usable : 0;
                    break;
                }
                if (usable) {
                    pairs[pairCount++] = i;
                }
            }
        }
    }
    if (firstCount == 0 && pairCount == 0) {
        func_02027a2c();
        return 0;
    }
    if (pairCount > 0 && firstCount > 0) {
        if (rand() * 100 / 32768 < 50) {
            usePair = 1;
        }
    } else if (pairCount > 0) {
        usePair = 1;
    }
    if (usePair) {
        int index = pairs[pairCount * rand() / 32768];

        a->unk14 = entry->unk14[index].unk0;
        a->unk16 = entry->unk14[index].unk2;
    } else {
        a->unk14 = entry->unk0[first[firstCount * rand() / 32768]];
        a->unk16 = entry->unka[second[secondCount * rand() / 32768]];
    }
    func_02027a2c();
    a->unk10_24 = id;
    return 1;
}
