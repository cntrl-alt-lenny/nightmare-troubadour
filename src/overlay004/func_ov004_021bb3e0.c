typedef unsigned int u32;

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

typedef struct {
    int unk0;
    int unk4;
} UnkStruct;

extern char data_ov004_021bed30[];
extern char data_ov004_021beda4[];
extern UnkStruct data_ov004_021bedd4;
extern u32 data_02067c84;
extern u32 data_02093e54;

extern int func_ov004_021bcea4(void *self);
extern int func_ov004_021bda0c(void *self);
extern int func_ov004_021bdb74(UnkStruct *self);
extern int ScriptPlayer_Update(void);
extern void func_0200b2dc(void);
/* Empty lists: these two ignore the object that is passed to them here. */
extern int func_ov004_021bce9c(void *self);
extern int func_ov004_021bda04(void *self);
extern int func_ov004_021bdb44(UnkStruct *self);
extern int ScriptPlayer_Draw(void);
extern void func_0200aec4(void);

int func_ov004_021bb3e0(void) {
    int first;
    int second;

    first = func_ov004_021bcea4(data_ov004_021bed30);
    second = func_ov004_021bda0c(data_ov004_021beda4);
    func_ov004_021bdb74(&data_ov004_021bedd4);
    ScriptPlayer_Update();
    func_0200b2dc();
    func_ov004_021bce9c(data_ov004_021bed30);
    func_ov004_021bda04(data_ov004_021beda4);
    func_ov004_021bdb44(&data_ov004_021bedd4);
    ScriptPlayer_Draw();
    func_0200aec4();
    REG_SWAP_BUFFERS = (data_02067c84 << 1) | data_02093e54;
    if (first == 0 && second == 0) {
        return 1;
    }
    return 0;
}
