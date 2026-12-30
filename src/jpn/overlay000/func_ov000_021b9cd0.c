#include "../game/ov000_shared.h"

extern int func_ov000_021ba0b0(int index, int id);
extern int func_ov000_021b9a00(int index, int id);
extern void func_ov000_021b96bc(int index);
extern int func_ov000_021babd0(void);
extern int func_ov000_021baa2c(int index);
extern int Card_IsFusion(int id);

int func_ov000_021b9cd0(int from, int id, int to) {
    Ov000_0225a858 *state = &data_ov000_0226f6d8;

    switch (from) {
    case 0:
    case 4:
        if (func_ov000_021ba0b0(to, id)) {
            return 1;
        }
        func_ov000_021b9a00(from, id);
        func_ov000_021b96bc(from);
        func_ov000_021b96bc(to);
        return 0;
    case 1:
    case 2:
        switch (to) {
        case 0:
        case 4:
            if (func_ov000_021ba0b0(to, id)) {
                return 1;
            }
            func_ov000_021b9a00(from, id);
            func_ov000_021b96bc(from);
            func_ov000_021b96bc(to);
            return 0;
        case 1: {
            int count = func_ov000_021babd0();

            if (count >= (state->unk26B0 >= 1 ? 1 : 0) * 15 + 80) {
                return 1;
            }
            func_ov000_021b9a00(from, id);
            func_ov000_021ba0b0(to, id);
            func_ov000_021b96bc(from);
            func_ov000_021b96bc(to);
            return 0;
        }
        case 2:
            if (!Card_IsFusion(id)) {
                int limit = state->unk26B0 == 1 ? 30 : 15;

                if (func_ov000_021baa2c(2) < limit) {
                    func_ov000_021b9a00(from, id);
                    func_ov000_021ba0b0(to, id);
                    func_ov000_021b96bc(from);
                    func_ov000_021b96bc(to);
                    return 0;
                }
            }
            return 1;
        }
        break;
    }
    return 0;
}
