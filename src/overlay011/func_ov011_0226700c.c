typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xd74];
    u32 unkd74_0 : 1;
    u32 unkd74_1 : 4;
    u32 unkd74_5 : 4;
    int unkd74_9 : 8;
    u32 unkd74_17 : 15;
} UnkStruct_0227c6c8;

typedef struct {
    u8 pad0[0x330];
    u32 unk330_0 : 8;
    u32 unk330_8 : 1;
    u32 unk330_9 : 4;
    u32 unk330_13 : 5;
    u32 unk330_18 : 5;
    u32 unk330_23 : 8;
    u32 unk330_31 : 1;
} UnkStruct_0227d6c8;

extern UnkStruct_0227c6c8 data_ov011_0227c6c8;
extern UnkStruct_0227d6c8 data_ov011_0227d6c8;
extern char data_ov011_0227d0cc[];
/* Its definition is written as void, but the result in r0 is used here. */
extern int func_ov011_02268128(void);
extern void func_ov011_022674cc(void);
extern void func_ov011_0226a278(void *);
extern void func_ov011_02268bd0(void);

void func_ov011_0226700c(void) {
    data_ov011_0227c6c8.unkd74_5 = 0;
    data_ov011_0227c6c8.unkd74_9 = 0;
    data_ov011_0227d6c8.unk330_0 = 5;
    data_ov011_0227d6c8.unk330_18 = func_ov011_02268128();
    data_ov011_0227d6c8.unk330_23 = 0;
    func_ov011_022674cc();
    func_ov011_0226a278(data_ov011_0227d0cc);
    func_ov011_02268bd0();
}
