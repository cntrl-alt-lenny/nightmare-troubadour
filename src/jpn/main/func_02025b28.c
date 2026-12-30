extern int ScriptPlayer_GetOption(int index);
extern void SpriteList_Clear(int);
extern void SpriteList_Send(int);
extern void func_020061a0(int);

int func_02025b28(void) {
    if (ScriptPlayer_GetOption(0)) {
        SpriteList_Clear(1);
        SpriteList_Clear(2);
        SpriteList_Send(1);
        SpriteList_Send(2);
        func_020061a0(1);
        func_020061a0(2);
    }
    return 1;
}
