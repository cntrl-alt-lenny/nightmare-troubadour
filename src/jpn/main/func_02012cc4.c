extern char *data_020680cc[];

int func_02012cc4(int index) {
    char *name = data_020680cc[index];

    return (name[5] - '0') * 10 + (name[6] - '0');
}
