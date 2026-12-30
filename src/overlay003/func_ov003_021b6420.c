typedef unsigned short u16;
typedef unsigned int u32;

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

extern char data_ov003_021ba710[];
extern char data_ov003_021bb224[];
extern u32 data_02067c84;
extern u32 data_02093e54;
extern Unk02094c60 data_02094c60;
extern int func_ov003_021b6e88(void *self);
extern int func_ov003_021b7c5c(void *self);
extern int ScriptPlayer_Update(void);
extern void func_0200b2dc(void);
/* Empty list: the definition ignores the handle that is passed here. */
extern int func_ov003_021b6e80(void *self);
extern int func_ov003_021b7c10(void *self);
extern int ScriptPlayer_Draw(void);
extern void func_0200aec4(void);

int func_ov003_021b6420(void) {
    func_ov003_021b6e88(data_ov003_021ba710);
    func_ov003_021b7c5c(data_ov003_021bb224);
    ScriptPlayer_Update();
    func_0200b2dc();
    func_ov003_021b6e80(data_ov003_021ba710);
    func_ov003_021b7c10(data_ov003_021bb224);
    ScriptPlayer_Draw();
    func_0200aec4();
    REG_SWAP_BUFFERS = (data_02067c84 << 1) | data_02093e54;
    return data_02094c60.unk44 & 8;
}
