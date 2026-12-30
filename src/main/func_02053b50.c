typedef struct {
    unsigned short command;
    unsigned short pad02;
    unsigned short *parent;
    unsigned char unk08[0x18];
    unsigned int unk20;
    unsigned short pad24;
    unsigned short unk26;
} StartConnectCommand;

typedef struct {
    unsigned char pad00[0xc];
    StartConnectCommand *command;
} WmWork;

extern void *WMi_GetSystemWork(void);
extern int WMi_CheckStateEx(int count, ...);
extern void DC_StoreRange(const void *start, unsigned int size);
extern void WMi_SetCallbackTable(int index, int callback);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void MI_CpuFill8(void *dst, unsigned char value, unsigned int size);
extern int WMi_SendCommand(int command, int count, ...);

int func_02053b50(int callback, unsigned short *parent, void *unk08, unsigned int unk20,
    unsigned short unk26) {
    WmWork *work;
    StartConnectCommand *command;
    int result;

    result = WMi_CheckStateEx(1, 2);
    if (result != 0) {
        return result;
    }
    if (parent == 0) {
        return 6;
    }
    DC_StoreRange(parent, *parent << 1);
    WMi_SetCallbackTable(12, callback);
    work = WMi_GetSystemWork();
    command = work->command;
    command->command = 12;
    command->parent = parent;
    if (unk08 != 0) {
        MI_CpuCopyBytes(unk08, command->unk08, sizeof(command->unk08));
    } else {
        MI_CpuFill8(command->unk08, 0, sizeof(command->unk08));
    }
    command->unk20 = unk20;
    command->unk26 = unk26;
    result = WMi_SendCommand(12, 0);
    if (result == 0) {
        result = 2;
    }
    return result;
}
