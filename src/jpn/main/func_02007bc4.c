extern int data_0209363c[];
extern void Recipe_DoNothing(void);

int func_02007bc4(int index, int bit) {
    int flags;

    Recipe_DoNothing();
    flags = data_0209363c[index];
    return flags & (1u << bit);
}
