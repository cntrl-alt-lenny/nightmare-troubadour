typedef unsigned int u32;

/* an argument is either the address or the number of a text */
typedef union {
    int number;
    char *text;
} ScriptArg;

typedef struct {
    int unk0;
    ScriptArg unk4[3];
} ScriptCommand;

extern char *func_ov000_021c408c(int arg0);
extern char *func_ov000_021c2c00(char *text);
extern void func_ov000_021c09bc(u32 arg0, char *arg1, char *arg2);

int func_ov000_021c2ae0(ScriptCommand *command) {
    char *texts[2];
    int i;

    texts[0] = texts[1] = 0;
    for (i = 1; i < 3; i++) {
        if ((u32)command->unk4[i].text & 0xff000000) {
            texts[i - 1] = func_ov000_021c2c00(command->unk4[i].text);
        } else {
            texts[i - 1] = func_ov000_021c2c00(func_ov000_021c408c(command->unk4[i].number));
        }
    }
    func_ov000_021c09bc(command->unk4[0].number, texts[0], texts[1]);
    return 1;
}
