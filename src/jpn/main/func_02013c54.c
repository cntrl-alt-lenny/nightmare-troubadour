#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern int func_020198f0(void);
extern unsigned int func_02017ea0(Main_020192dc *arg0);
extern unsigned int func_02018920(int index);
extern int func_02018390(void);
extern int func_02018b58(void);
extern int rand(void);
extern int func_02018774(void);
extern int func_02018ad8(void);
extern int func_02019868(int id, int index);
extern int func_02018fd0(int id);
extern int func_02013f8c(int arg0);
extern int func_02018ea4(int id);
extern int func_02018438(int id);

int func_02013c54(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019880();
    int id = func_020198f0();
    unsigned int kind = func_02017ea0(arg0);
    int result = 0;

    switch (kind) {
    case 2: {
        int value = func_02018920(0);
        int count = func_02018390();
        int rate = func_02018b58();

        if (count != 0 && work->unk494_0) {
            if (rate * count / 0x190000 > rand() * 101 / 32768) {
                UnkStruct_02018270 list[16];
                int num;

                arg0->unkc |= 0x1000;
                func_02018068(value, 2, list, &num);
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
        if (func_02018774() && !func_02019868(id, func_02018ad8()) && !func_02018fd0(id)) {
            arg0->unkc |= func_02013f8c(id);
        }
        break;
    case 11: {
        int card = arg0->unk10_0;

        if (!func_02018ea4(card)) {
            int chance = 0;

            switch (func_02018438(card)) {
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
        } else if (func_02018ea4(card)) {
            int chance = 0;

            switch (func_02018438(card)) {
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
        int target = func_020198f0();

        if (!func_02019868(target, func_02018ad8()) && !func_02018fd0(target)) {
            arg0->unkc |= func_02013f8c(target);
        }
        break;
    }
    case 12:
        break;
    }
    return result;
}
