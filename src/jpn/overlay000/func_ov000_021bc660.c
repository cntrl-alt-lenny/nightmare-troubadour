typedef unsigned short u16;

typedef int (*Compare)(const void *left, const void *right);

extern int func_ov000_021bc380(const void *left, const void *right);
extern int func_ov000_021bc328(const void *left, const void *right);
extern int func_ov000_021bc2d0(const void *left, const void *right);
extern int func_ov000_021bc27c(const void *left, const void *right);
extern int func_ov000_021bc24c(const void *left, const void *right);
extern int func_ov000_021bc218(const void *left, const void *right);
extern int func_ov000_021bc1d8(const void *left, const void *right);
extern int func_ov000_021bc1a8(const void *left, const void *right);
extern int func_ov000_021bc178(const void *left, const void *right);
extern void func_02056d84(void *base, int count, int size, Compare compare);

void func_ov000_021bc660(int order, void *base, int count) {
    Compare compare;

    switch (order) {
    case 1:
        compare = func_ov000_021bc380;
        break;
    case 2:
        compare = func_ov000_021bc328;
        break;
    case 3:
        compare = func_ov000_021bc2d0;
        break;
    case 6:
        compare = func_ov000_021bc27c;
        break;
    case 5:
        compare = func_ov000_021bc24c;
        break;
    case 4:
        compare = func_ov000_021bc218;
        break;
    case 7:
        compare = func_ov000_021bc1d8;
        break;
    case 9:
        compare = func_ov000_021bc1a8;
        break;
    case 8:
        compare = func_ov000_021bc178;
        break;
    case 0:
    default:
        compare = 0;
        break;
    }
    func_02056d84(base, count, 4, compare);
}
