int func_ov011_02263ef0(int value) {
    int count = 0;

    if (value == 0) {
        return 1;
    }
    while (value != 0) {
        value /= 10;
        count++;
    }
    return count;
}
