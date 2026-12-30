extern int data_02188d6c[];

int ScriptPlayer_SetOption(int option, int value) {
    data_02188d6c[option] = value;
    return 1;
}
