typedef unsigned int u32;

extern int func_ov015_0227873c(void);
extern u32 func_ov015_022774b8(void);

int func_ov015_02278958(void) {
    switch (func_ov015_0227873c()) {
    case 2:
    case 3:
    case 6:
    case 7:
        return 1;
    }
    switch (func_ov015_022774b8()) {
    case 0:
    case 2:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 13:
    case 14:
        return 1;
    }
    return 0;
}
