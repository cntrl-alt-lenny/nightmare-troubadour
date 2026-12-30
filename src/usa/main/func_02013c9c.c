#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern int func_02019938(void);
extern unsigned int func_02017ee8(Main_020192dc *arg0);
extern unsigned int func_02018968(int index);
extern int func_020183d8(void);
extern int func_02018ba0(void);
extern int rand(void);
extern int func_020187bc(void);
extern int func_02018b20(void);
extern int func_020198b0(int id, int index);
extern int func_02019018(int id);
extern int func_02013fd4(int arg0);
extern int func_02018eec(int id);
extern int func_02018480(int id);

int func_02013c9c(Main_020192dc *arg0) {
    Main_02019a88 *work = func_020198c8();
    int id = func_02019938();
    unsigned int kind = func_02017ee8(arg0);
    int result = 0;

    switch (kind) {
    case 2: {
        int value = func_02018968(0);
        int count = func_020183d8();
        int rate = func_02018ba0();

        if (count != 0 && work->unk494_0) {
            if (rate * count / 0x190000 > rand() * 101 / 32768) {
                UnkStruct_02018270 list[16];
                int num;

                arg0->unkc |= 0x1000;
                func_020180b0(value, 2, list, &num);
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
        if (func_020187bc() && !func_020198b0(id, func_02018b20()) && !func_02019018(id)) {
            arg0->unkc |= func_02013fd4(id);
        }
        break;
    case 11: {
        int card = arg0->unk10_0;

        if (!func_02018eec(card)) {
            int chance = 0;

            switch (func_02018480(card)) {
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
        } else if (func_02018eec(card)) {
            int chance = 0;

            switch (func_02018480(card)) {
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
        int target = func_02019938();

        if (!func_020198b0(target, func_02018b20()) && !func_02019018(target)) {
            arg0->unkc |= func_02013fd4(target);
        }
        break;
    }
    case 12:
        break;
    }
    return result;
}
