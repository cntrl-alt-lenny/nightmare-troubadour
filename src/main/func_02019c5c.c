extern int Wh_GetState(void);

int func_02019c5c(void) {
    switch (Wh_GetState()) {
    case 8:
    case 9:
    case 10:
        return 1;
    }
    return 0;
}
