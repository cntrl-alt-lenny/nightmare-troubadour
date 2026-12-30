typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int result;
    int backupType;
    char pad8[0x10];
    int capacity;
    int sectorSize;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
} CardRequest;

typedef struct {
    CardRequest *request;
} CardService;

extern CardService gCartridgeState;
extern void MI_CpuFill8(void *dst, int value, u32 size);

void func_02051d98(int backupType) {
    CardRequest *backup = gCartridgeState.request;

    MI_CpuFill8(&backup->capacity, 0, 0x28);
    backup->backupType = backupType;
    if (backupType != 0) {
        int capacity = 1 << ((backupType >> 8) & 0xff);
        int kind = backupType & 0xff;

        backup->capacity = capacity;
        if (kind == 1) {
            switch (capacity) {
            case 0x200:
                backup->unk20 = 0x10;
                backup->unk24 = 1;
                backup->unk28 = 0x4f;
                return;
            case 0x2000:
                backup->unk20 = 0x20;
                backup->unk24 = 2;
                backup->unk28 = 0x4f;
                return;
            case 0x10000:
                backup->unk20 = 0x80;
                backup->unk24 = 2;
                backup->unk28 = 0x9e;
                return;
            }
        } else if (kind == 2) {
            switch (capacity) {
            case 0x40000:
                backup->unk2c = 0x18b;
                backup->unk30 = 0x127f;
                backup->unk3c = 0x127f;
                backup->unk38 = 0x13435;
                backup->unk34 = 0x13435;
                break;
            case 0x80000:
            case 0x100000:
                backup->unk2c = 0x18b;
                backup->unk30 = 0;
                backup->unk3c = 0x127f;
                backup->unk38 = 0x13435;
                break;
            default:
                goto rejectBackupType;
            }
            backup->sectorSize = 0x10000;
            backup->unk20 = 0x100;
            backup->unk24 = 3;
            backup->unk28 = 0x4f;
            return;
        } else if (kind == 3) {
            switch (capacity) {
            case 0x2000:
            case 0x8000:
                backup->unk20 = capacity;
                backup->unk24 = 2;
                return;
            }
        }
    rejectBackupType: /* All unsupported types and capacities use the same error exit. */
        backup->backupType = 0;
        backup->capacity = 0;
        gCartridgeState.request->result = 3;
        return;
    }
}
