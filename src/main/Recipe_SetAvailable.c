extern int data_02094f5c[][1];
extern void Recipe_DoNothing(void);

void Recipe_SetAvailable(int group, int index, int available) {
    int *bits = data_02094f5c[group];
    int value;

    Recipe_DoNothing();
    value = *bits;
    value &= ~(1 << index);
    value |= available << index;
    *bits = value;
}
