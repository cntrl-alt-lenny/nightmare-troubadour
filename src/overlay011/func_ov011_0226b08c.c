typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xc00];
    u32 unkc00_0 : 16;
    u32 unkc00_16 : 1;
    u32 unkc00_17 : 4;
} Ov011_0227da00;

extern Ov011_0227da00 data_ov011_0227da00;
extern char data_020975a8[];
/* Its definition ignores the argument that is passed here. */
extern void func_ov011_022662b8(int arg0);
extern void func_ov000_021bd9ac(void);
extern void func_ov000_021bd858(void);
extern void func_ov000_021bd3e0(char *arg0, int arg1);
extern void func_ov000_021bde20(int mode, int index, int arg2);
extern void func_ov000_021bb868(int index);
extern void func_ov011_022604c4(void);
extern void func_ov011_02265500(u8 *param);
extern void func_ov011_02265530(void);

int func_ov011_0226b08c(u32 index) {
    Ov011_0227da00 *ptr = &data_ov011_0227da00;

    switch (index) {
    case 0:
        ptr->unkc00_17 = 1;
        func_ov011_022662b8(1);
        break;
    case 1:
        ptr->unkc00_17 = 2;
        func_ov011_022662b8(1);
        break;
    case 2:
        ptr->unkc00_17 = 3;
        func_ov011_022662b8(1);
        break;
    case 3:
        func_ov000_021bd9ac();
        func_ov000_021bd858();
        func_ov000_021bd3e0(data_020975a8, 1);
        func_ov000_021bde20(1, 0, 0);
        func_ov000_021bde20(7, 1, 0);
        func_ov000_021bde20(7, 2, 0);
        func_ov000_021bb868(1);
        func_ov000_021bb868(2);
        func_ov011_022604c4();
        func_ov011_02265500((u8 *)data_020975a8);
        func_ov011_02265530();
        break;
    case 4:
        func_ov000_021bd9ac();
        func_ov000_021bd858();
        func_ov000_021bde20(1, 0, 0);
        func_ov000_021bde20(7, 1, 0);
        func_ov000_021bde20(7, 2, 0);
        func_ov011_022604c4();
        break;
    }
    return 1;
}
