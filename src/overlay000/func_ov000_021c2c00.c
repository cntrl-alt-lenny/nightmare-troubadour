typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x14];
    u16 unk14;
    u16 unk16;
} Struct_020192dc;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
} Struct_02096fa8;

extern HeapInfo data_02096f64;
extern Struct_02096fa8 data_02096fa8;
extern char data_02097575[];
extern char data_02097586[];
extern char data_02097591[];
extern const char data_ov000_02258270[];
extern const char data_ov000_02258280[];
extern const char data_ov000_0225828c[];
extern const char data_ov000_02258298[];
extern const char data_ov000_022582a0[];

extern Struct_020192dc *func_020192dc(void);
extern int Runtime_GetStringLength(const char *text);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern int strncmp(const unsigned char *left, const unsigned char *right, unsigned int count);
extern char *strcpy(char *dst, const char *src);
extern void func_02027d90(int arg0);
extern char *Card_GetName(int id);
extern void func_02027bd4(void);

char *func_ov000_021c2c00(char *text) {
    Struct_020192dc *work = func_020192dc();
    char *copy = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, Runtime_GetStringLength(text) + 0x80, -4);
    char *name;
    int from, to;

    if (copy) {
        func_02007564(copy, 0);
    }
    copy[0] = 0;
    from = to = 0;
    while (text[from]) {
        switch (text[from]) {
        case 'P':
            if (!strncmp((u8 *)text + from, (u8 *)data_ov000_02258270, 13)) {
                strcpy(copy + to, data_02097575);
                to += Runtime_GetStringLength(data_02097575);
                from += 13;
                continue;
            }
            break;
        case 'O':
            if (!strncmp((u8 *)text + from, (u8 *)data_ov000_02258280, 9)) {
                func_02027d90(data_02096fa8.unk4_0);
                name = Card_GetName(work->unk14);
                strcpy(copy + to, name);
                to += Runtime_GetStringLength(name);
                from += 9;
                func_02027bd4();
                continue;
            }
            break;
        case 'Y':
            if (!strncmp((u8 *)text + from, (u8 *)data_ov000_0225828c, 10)) {
                func_02027d90(data_02096fa8.unk4_0);
                name = Card_GetName(work->unk16);
                strcpy(copy + to, name);
                to += Runtime_GetStringLength(name);
                from += 10;
                func_02027bd4();
                continue;
            }
            break;
        case 'T':
            if (!strncmp((u8 *)text + from, (u8 *)data_ov000_02258298, 6)) {
                strcpy(copy + to, data_02097586);
                to += Runtime_GetStringLength(data_02097586);
                from += 6;
                continue;
            }
            break;
        case 'C':
            if (!strncmp((u8 *)text + from, (u8 *)data_ov000_022582a0, 6)) {
                strcpy(copy + to, data_02097591);
                to += Runtime_GetStringLength(data_02097591);
                from += 6;
                continue;
            }
            break;
        }
        copy[to++] = text[from++];
    }
    copy[to] = 0;
    return copy;
}
