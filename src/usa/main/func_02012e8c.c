int func_02012e8c(int time) {
    if (time < 69) {
        return time * 4 / 69;
    }
    if (time < 126) {
        return (time - 69) * 4 / 57 + 4;
    }
    if (time < 183) {
        return (time - 126) * 4 / 57 + 8;
    }
    return (time - 183) * 4 / 73 + 12;
}
