typedef struct Script Script;

typedef struct {
    Script *script;
    int state;
    int timer;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
} ScriptHolder;

extern int data_0206ada0[];
extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_ov007_021b692c(ScriptHolder *holder, int show);
extern int func_ov007_021b6868(ScriptHolder *holder);
extern int func_ov007_021b6768(ScriptHolder *holder, int row, int line);

int func_ov007_021b6ba8(ScriptHolder *holder) {
    holder->unk10 = 0xb6;
    holder->unk14 = 0;
    holder->unk18 = 0;
    holder->unk1C = 0xc0;
    holder->unk20 = 0;
    holder->unk24 = 0;
    holder->unk28 = 0;
    holder->unk2C = 0;
    holder->script = func_0201f130(data_0206ada0);
    Script_Start(holder->script);
    ScriptObject_SetValue(Script_FindObject(holder->script, 4, 0), 0, 1);
    func_ov007_021b692c(holder, 1);
    func_ov007_021b6868(holder);
    {
        int line = holder->unk14;
        int row;

        holder->unk14 = line + 1;
        row = holder->unk18;
        holder->unk18 = row + 1;
        func_ov007_021b6768(holder, row, line);
    }
    return 1;
}
