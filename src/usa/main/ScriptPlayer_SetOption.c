extern int data_02188e6c[];

int ScriptPlayer_SetOption(int option, int value) {
    data_02188e6c[option] = value;
    return 1;
}
