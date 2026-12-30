extern char *data_02068d4c[];

int func_02012ecc(int index) {
    char *name = data_02068d4c[index];

    return (name[5] - '0') * 10 + (name[6] - '0');
}
