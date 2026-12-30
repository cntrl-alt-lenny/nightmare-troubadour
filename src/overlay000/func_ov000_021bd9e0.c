extern int Card_HasSameName(int first, int second);

int func_ov000_021bd9e0(int first, int second) {
    if (first == second) return 1;
    return Card_HasSameName(first, second);
}
