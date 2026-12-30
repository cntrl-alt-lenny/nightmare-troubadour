typedef unsigned int u32;

typedef struct {
    int unk0;
    int keys[5];
    u32 ages[5];
} Ov020ButtonPanel;

extern void func_ov020_0226ad6c(void *unused, int slot, int action);

int func_ov020_0226acd0(Ov020ButtonPanel *menu, int action) {
    int i, oldest;

    for (i = oldest = 0; i < 5; i++) {
        if (menu->keys[i] == action) {
            menu->ages[i] = 0;
            return (i << 12) + 0x1800;
        }
    }
    for (i = 1; i < 5; i++) {
        if (menu->ages[i] > menu->ages[oldest]) {
            oldest = i;
        }
    }
    func_ov020_0226ad6c(menu, oldest, action);
    menu->keys[oldest] = action;
    menu->ages[oldest] = 0;
    return (oldest << 12) + 0x1800;
}
