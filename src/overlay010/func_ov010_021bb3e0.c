typedef unsigned int u32;

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

typedef struct {
    int unk0;
    int unk4;
} UnkStruct;

extern char data_ov010_021bfc3c[];
extern char data_ov010_021c0844[];
extern UnkStruct data_ov010_021c0870;
extern u32 data_02067c84;
extern u32 data_02093e54;

extern int func_ov010_021be3b4(void *self);
extern int func_ov010_021beb34(void *self);
extern int func_ov010_021bf514(UnkStruct *self);
extern int ScriptPlayer_Update(void);
extern void func_0200b2dc(void);
/* Empty lists: these two ignore the object that is passed to them here. */
extern int func_ov010_021be3ac(void *self);
extern int func_ov010_021beb2c(void *self);
extern int func_ov010_021bf4e4(UnkStruct *self);
extern int ScriptPlayer_Draw(void);
extern void func_0200aec4(void);

int func_ov010_021bb3e0(void) {
    int first;
    int second;

    first = func_ov010_021be3b4(data_ov010_021bfc3c);
    second = func_ov010_021beb34(data_ov010_021c0844);
    func_ov010_021bf514(&data_ov010_021c0870);
    ScriptPlayer_Update();
    func_0200b2dc();
    func_ov010_021be3ac(data_ov010_021bfc3c);
    func_ov010_021beb2c(data_ov010_021c0844);
    func_ov010_021bf4e4(&data_ov010_021c0870);
    ScriptPlayer_Draw();
    func_0200aec4();
    REG_SWAP_BUFFERS = (data_02067c84 << 1) | data_02093e54;
    if (first == 0 && second == 0) {
        return 1;
    }
    return 0;
}
