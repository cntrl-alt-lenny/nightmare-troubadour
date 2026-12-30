/* `pop {.., lr}; bx lr` up to 1.2/sp2p3, `pop {.., pc}` from 1.2/sp3, no `sub sp, sp, #4` in 2.0. */
extern int g(int);
int f(int x) { return g(x) + 1; }
