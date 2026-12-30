typedef unsigned int u32;

typedef struct {
    char pad0[0x18];
    int unk18_0 : 2;
    int unk18_2 : 5;
    int unk18_7 : 5;
} UnkStruct_020192dc;

extern UnkStruct_020192dc *func_020192dc(void);
extern int func_02009f3c(void);
extern void func_02011f18(int arg0);
extern u32 func_020188ec(void);
extern unsigned int func_02018b28(int index);
extern int func_02013010(void);
extern void func_02012000(int duelist, int duelType, int value);
extern void func_020187f8(int duelist);

void func_02009e84(int duelist) {
    int value = func_020192dc()->unk18_2;
    int duelType = func_020192dc()->unk18_7;

    if (func_02009f3c()) {
        func_02011f18(duelType - 10);
    } else {
        if (value == -1) {
            if (func_020188ec()) {
                value = 13;
            } else {
                switch (func_02018b28(0)) {
                case 1:
                    value = func_02013010();
                    break;
                case 2:
                    value = func_02013010() + 5;
                    break;
                }
            }
        }
        if (duelType == -1) {
            duelType = 0;
        }
        func_02012000(duelist, duelType, value);
    }
    func_020187f8(duelist);
}
