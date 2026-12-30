extern void Wh_SetError(int code);
extern int func_02054da0(void (*callback)(void *event));
extern void func_0201ddcc(void *event);

int func_0201de38(void) {
    int result = func_02054da0(func_0201ddcc);

    if (result != 2) {
        Wh_SetError(result);
        return 0;
    }
    return 1;
}
