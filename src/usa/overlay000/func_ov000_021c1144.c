extern void Recipe_SetAvailable(int group, int index, int available);

int func_ov000_021c1144(int *args) {
    Recipe_SetAvailable(1, args[1] - 1, 1);
    return 1;
}
