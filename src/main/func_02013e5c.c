#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern int func_02019af8(void);
extern unsigned int func_020180a8(Main_020192dc *arg0);
extern unsigned int func_02018b28(int index);
extern int func_02018598(void);
extern int func_02018d60(void);
extern int rand(void);
extern int func_0201897c(void);
extern int func_02018ce0(void);
extern int func_02019a70(int id, int index);
extern int func_020191d8(int id);
extern int func_02014194(int arg0);
extern int func_020190ac(int id);
extern int func_02018640(int id);

int func_02013e5c(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019a88();
    int id = func_02019af8();
    unsigned int kind = func_020180a8(arg0);
    int result = 0;

    switch (kind) {
    case 2: {
        int value = func_02018b28(0);
        int count = func_02018598();
        int rate = func_02018d60();

        if (count != 0 && work->unk494_0) {
            if (rate * count / 0x190000 > rand() * 101 / 32768) {
                UnkStruct_02018270 list[16];
                int num;

                arg0->unkc |= 0x1000;
                func_02018270(value, 2, list, &num);
                arg0->unk10_0 = list[num * rand() / 32768].unk0;
                arg0->unkc |= 0x800;
                work->unk494_14 = 1;
                switch (work->unk4b0) {
                case 1:
                    if (!work->unk494_9 && arg0->unk10_0 == 0x20) {
                        work->unk494_9 = 1;
                        result = 1;
                    } else if (!work->unk494_10 && arg0->unk10_0 == 0x21) {
                        work->unk494_10 = 1;
                        result = 1;
                    }
                    break;
                case 8:
                    if (!work->unk494_12 && arg0->unk10_0 == 0xf) {
                        work->unk494_12 = 1;
                        result = 1;
                    }
                    break;
                }
            }
        }
        break;
    }
    case 10:
        if (func_0201897c() && !func_02019a70(id, func_02018ce0()) && !func_020191d8(id)) {
            arg0->unkc |= func_02014194(id);
        }
        break;
    case 11: {
        int card = arg0->unk10_0;

        if (!func_020190ac(card)) {
            int chance = 0;

            switch (func_02018640(card)) {
            case 4:
                chance = 60;
                break;
            case 5:
                chance = 100;
                break;
            }
            if (chance > rand() * 100 / 32768) {
                arg0->unkc |= 0x4000;
            }
        } else if (func_020190ac(card)) {
            int chance = 0;

            switch (func_02018640(card)) {
            case 4:
                chance = 30;
                break;
            case 5:
                chance = 40;
                break;
            }
            if (chance > rand() * 100 / 32768) {
                arg0->unkc |= 0x8000;
            }
        }
        break;
    }
    case 6:
    case 8: {
        int target = func_02019af8();

        if (!func_02019a70(target, func_02018ce0()) && !func_020191d8(target)) {
            arg0->unkc |= func_02014194(target);
        }
        break;
    }
    case 12:
        break;
    }
    return result;
}
