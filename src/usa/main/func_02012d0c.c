extern char *data_0206810c[];

int func_02012d0c(int index) {
    char *name = data_0206810c[index];

    return (name[5] - '0') * 10 + (name[6] - '0');
}
