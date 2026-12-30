typedef unsigned char u8;

extern const u8 data_ov000_021c7c14[][2];
extern const u8 data_ov000_021c7c15[][2];

extern int func_ov000_021c26d8(void);
extern int func_02013010(void);
extern void func_ov000_021bfeb0(int, int, int);

int func_ov000_021c2638(int *args) {
    int index = func_ov000_021c26d8();

    if (args[1] == -1) {
        func_ov000_021bfeb0(data_ov000_021c7c14[index][0], data_ov000_021c7c15[index][0], func_02013010());
    } else {
        func_ov000_021bfeb0(data_ov000_021c7c14[index][0], data_ov000_021c7c15[index][0], args[1]);
    }
    return 1;
}
