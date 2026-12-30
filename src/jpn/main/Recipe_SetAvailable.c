extern int data_0209363c[];
extern void Recipe_DoNothing(void);

void Recipe_SetAvailable(int group, int index, int available) {
    int *bits = &data_0209363c[group];
    int value;

    Recipe_DoNothing();
    value = *bits;
    value &= ~(1u << index);
    value |= (unsigned int)available << index;
    *bits = value;
}
