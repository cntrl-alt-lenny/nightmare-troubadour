typedef unsigned int u32;

typedef struct Object Object;

struct Object {
    char pad0[0xb8];
    void (*unkB8)(Object *);
    char padbc[0x20];
};

typedef struct Ov000Button {
    u32 active : 1;
    u32 shown : 1;
    u32 unk0_2 : 30;
    char pad4[0xc];
    int (*draw)(struct Ov000Button *button);
} Ov000Button;

typedef struct {
    Object unk0[25];
    char pad157c[0x10];
} Ov011Row;

typedef struct {
    Object unk0[3];
    char pad294[0xc];
} Entry;

typedef struct {
    Ov011Row unk0[4];
    Entry unk5630[40];
    Object unkbf30;
    char padc00c[0x10];
    Object unkc01c;
    Object unkc0f8;
    Object unkc1d4;
    char padc2b0[0x1c];
    Ov000Button unkc2cc[2];
    Object unkc2f4[3];
    char padc588[4];
    Object unkc58c[4];
    Object unkc8fc;
    char padc9d8[0xc];
    u32 unkc9e4_0 : 1;
    u32 unkc9e4_1 : 31;
} Ov011_0226d06c;

extern Ov011_0226d06c data_ov011_0226d06c;

extern int func_ov000_021bb1ec(Object *obj);
extern void Ov000_DrawButton(Ov000Button *button);
extern void func_ov011_022606b4(void);

int func_ov011_0225fc48(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    Ov000Button *buttons;
    Ov011Row *row = work->unk0;
    int j;
    u32 i;

    for (i = 0; i < 4; i++, row++) {
        Object *obj = row->unk0;

        for (j = 0; j < 25; j++, obj++) {
            func_ov000_021bb1ec(obj);
        }
    }
    if (work->unkc9e4_0) {
        func_ov011_022606b4();
    }
    func_ov000_021bb1ec(&work->unkc01c);
    func_ov000_021bb1ec(&work->unkc0f8);
    func_ov000_021bb1ec(&work->unkc1d4);
    buttons = work->unkc2cc;
    Ov000_DrawButton(&buttons[0]);
    Ov000_DrawButton(&buttons[1]);
    for (i = 0; i < 3; i++) {
        func_ov000_021bb1ec(&work->unkc2f4[i]);
    }
    for (i = 0; i < 40; i++) {
        Entry *entry = &work->unk5630[i];

        func_ov000_021bb1ec(&entry->unk0[0]);
        func_ov000_021bb1ec(&entry->unk0[1]);
        func_ov000_021bb1ec(&entry->unk0[2]);
    }
    func_ov000_021bb1ec(&work->unkbf30);
    for (i = 0; i < 4; i++) {
        func_ov000_021bb1ec(&work->unkc58c[i]);
    }
    func_ov000_021bb1ec(&work->unkc8fc);
    return 1;
}
