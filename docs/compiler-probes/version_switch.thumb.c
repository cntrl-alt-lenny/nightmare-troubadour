/* A Thumb jump table: `add r0, pc; bx r0` in 1.2/base, `add pc, r0` later. */
#pragma thumb on
extern int g(int);
int f(int x) {
    switch (x) {
    case 0: return g(5);
    case 1: return g(7);
    case 2: return g(1);
    case 3: return g(9);
    case 4: return g(4);
    case 5: return g(8);
    }
    return 0;
}
