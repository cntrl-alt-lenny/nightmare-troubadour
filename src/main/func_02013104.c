int func_02013104(int time) {
    if (time < 0x45) {
        return 0;
    }
    if (time < 0x7e) {
        return 1;
    }
    if (time < 0xb7) {
        return 2;
    }
    return 3;
}
