int func_ov011_0227af10(int value) {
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
