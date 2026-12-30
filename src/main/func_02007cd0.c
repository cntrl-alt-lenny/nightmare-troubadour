extern int data_02094f5c[];
extern void Recipe_DoNothing(void);

int func_02007cd0(int index, int bit) {
    int flags;

    Recipe_DoNothing();
    flags = data_02094f5c[index];
    return flags & (1u << bit);
}
