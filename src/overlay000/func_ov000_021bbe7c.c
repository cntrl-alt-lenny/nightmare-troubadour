typedef struct {
    char pad0[0x26b0];
    int unk26B0;
} Unk_0225a858;

extern Unk_0225a858 data_ov000_0225a858;

extern int func_ov000_021bc25c(int index, int id);
extern int func_ov000_021bbbac(int index, int id);
extern void func_ov000_021bb868(int index);
extern int func_ov000_021bcd7c(void);
extern int func_ov000_021bcbd8(int index);
extern int Card_IsRitualMonster(int id);

int func_ov000_021bbe7c(int from, int id, int to) {
    Unk_0225a858 *state = &data_ov000_0225a858;

    switch (from) {
    case 0:
    case 4:
        if (func_ov000_021bc25c(to, id)) {
            return 1;
        }
        func_ov000_021bbbac(from, id);
        func_ov000_021bb868(from);
        func_ov000_021bb868(to);
        return 0;
    case 1:
    case 2:
        switch (to) {
        case 0:
        case 4:
            if (func_ov000_021bc25c(to, id)) {
                return 1;
            }
            func_ov000_021bbbac(from, id);
            func_ov000_021bb868(from);
            func_ov000_021bb868(to);
            return 0;
        case 1: {
            int count = func_ov000_021bcd7c();

            if (count >= (state->unk26B0 >= 1 ? 1 : 0) * 15 + 80) {
                return 1;
            }
            func_ov000_021bbbac(from, id);
            func_ov000_021bc25c(to, id);
            func_ov000_021bb868(from);
            func_ov000_021bb868(to);
            return 0;
        }
        case 2:
            if (!Card_IsRitualMonster(id)) {
                int limit = state->unk26B0 == 1 ? 30 : 15;

                if (func_ov000_021bcbd8(2) < limit) {
                    func_ov000_021bbbac(from, id);
                    func_ov000_021bc25c(to, id);
                    func_ov000_021bb868(from);
                    func_ov000_021bb868(to);
                    return 0;
                }
            }
            return 1;
        }
        break;
    }
    return 0;
}
