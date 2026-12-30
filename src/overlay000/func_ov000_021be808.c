typedef unsigned short u16;

typedef int (*Compare)(const void *left, const void *right);

extern int func_ov000_021be528(const void *left, const void *right);
extern int func_ov000_021be4d0(const void *left, const void *right);
extern int func_ov000_021be478(const void *left, const void *right);
extern int func_ov000_021be424(const void *left, const void *right);
extern int func_ov000_021be3f4(const void *left, const void *right);
extern int func_ov000_021be3c0(const void *left, const void *right);
extern int func_ov000_021be380(const void *left, const void *right);
extern int func_ov000_021be350(const void *left, const void *right);
extern int func_ov000_021be320(const void *left, const void *right);
extern void func_02057ab0(void *base, int count, int size, Compare compare);

void func_ov000_021be808(int order, void *base, int count) {
    Compare compare;

    switch (order) {
    case 1:
        compare = func_ov000_021be528;
        break;
    case 2:
        compare = func_ov000_021be4d0;
        break;
    case 3:
        compare = func_ov000_021be478;
        break;
    case 6:
        compare = func_ov000_021be424;
        break;
    case 5:
        compare = func_ov000_021be3f4;
        break;
    case 4:
        compare = func_ov000_021be3c0;
        break;
    case 7:
        compare = func_ov000_021be380;
        break;
    case 9:
        compare = func_ov000_021be350;
        break;
    case 8:
        compare = func_ov000_021be320;
        break;
    case 0:
    default:
        compare = 0;
        break;
    }
    func_02057ab0(base, count, 4, compare);
}
