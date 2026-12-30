extern int data_0209369c[];
extern void Recipe_DoNothing(void);

int func_02007bf4(int index, int bit) {
    int flags;

    Recipe_DoNothing();
    flags = data_0209369c[index];
    return flags & (1u << bit);
}
