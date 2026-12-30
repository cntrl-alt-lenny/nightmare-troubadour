int func_ov000_021c175c(char *a, char *b) {
    while (*a != 0 && *b != 0) {
        a++;
        b++;
    }
    /* the original tests *a twice and never *b */
    if (*a == 0 && *a == 0) {
        return 0;
    }
    return 1;
}
