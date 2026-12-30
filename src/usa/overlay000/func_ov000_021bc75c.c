typedef unsigned short u16;

typedef int (*Compare)(const void *left, const void *right);

extern int func_ov000_021bc47c(const void *left, const void *right);
extern int func_ov000_021bc424(const void *left, const void *right);
extern int func_ov000_021bc3cc(const void *left, const void *right);
extern int func_ov000_021bc378(const void *left, const void *right);
extern int func_ov000_021bc348(const void *left, const void *right);
extern int func_ov000_021bc314(const void *left, const void *right);
extern int func_ov000_021bc2d4(const void *left, const void *right);
extern int func_ov000_021bc2a4(const void *left, const void *right);
extern int func_ov000_021bc274(const void *left, const void *right);
extern void func_02056dc4(void *base, int count, int size, Compare compare);

void func_ov000_021bc75c(int order, void *base, int count) {
    Compare compare;

    switch (order) {
    case 1:
        compare = func_ov000_021bc47c;
        break;
    case 2:
        compare = func_ov000_021bc424;
        break;
    case 3:
        compare = func_ov000_021bc3cc;
        break;
    case 6:
        compare = func_ov000_021bc378;
        break;
    case 5:
        compare = func_ov000_021bc348;
        break;
    case 4:
        compare = func_ov000_021bc314;
        break;
    case 7:
        compare = func_ov000_021bc2d4;
        break;
    case 9:
        compare = func_ov000_021bc2a4;
        break;
    case 8:
        compare = func_ov000_021bc274;
        break;
    case 0:
    default:
        compare = 0;
        break;
    }
    func_02056dc4(base, count, 4, compare);
}
