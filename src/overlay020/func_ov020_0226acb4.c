typedef struct {
    char pad0[0x2c];
    int actions[1]; /* real length unknown */
} Ov020ActionMenu;

/* A negative action leaves the button as it is. */
void func_ov020_0226acb4(Ov020ActionMenu *menu, int button, int action) {
    if (action < 0) {
        return;
    }
    if (action != menu->actions[button]) {
        menu->actions[button] = action;
    }
}
