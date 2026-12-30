extern int ScriptPlayer_GetOption(int index);
extern void SpriteList_Clear(int);
extern void SpriteList_Send(int);
extern void func_020062a8(int);

int func_02025d18(void) {
    if (ScriptPlayer_GetOption(0)) {
        SpriteList_Clear(1);
        SpriteList_Clear(2);
        SpriteList_Send(1);
        SpriteList_Send(2);
        func_020062a8(1);
        func_020062a8(2);
    }
    return 1;
}
