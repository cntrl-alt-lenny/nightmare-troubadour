typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 language;
    u8 unk01;
    u8 birthday[2];
    u16 nickname[11];
    u16 nicknameLength;
    u16 text[26];
    u16 textLength;
} OwnerInfo;

extern void OS_GetOwnerInfo(OwnerInfo *out);

int func_020085dc(void) {
    OwnerInfo owner;

    OS_GetOwnerInfo(&owner);
    switch (owner.language) {
    case 2:
        return 3;
    case 3:
        return 2;
    case 4:
        return 4;
    case 5:
        return 5;
    case 0:
    case 1:
    default:
        return 1;
    }
}
