typedef unsigned short u16;
typedef struct Script Script;

typedef struct {
    Script *script;
    int state;
    int timer;
} ScriptHolder;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern ScriptHolder data_ov003_021bb3a8;
extern Unk02094c60 data_02094c60;
extern int func_ov003_021b96fc(ScriptHolder *holder);
extern int func_ov003_021b96f4(void *self);
extern int ScriptPlayer_Update(void);
extern int ScriptPlayer_Draw(void);

int func_ov003_021b9010(void) {
    func_ov003_021b96fc(&data_ov003_021bb3a8);
    ScriptPlayer_Update();
    func_ov003_021b96f4(&data_ov003_021bb3a8);
    ScriptPlayer_Draw();
    return data_02094c60.unk44 & 8;
}
