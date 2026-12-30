typedef unsigned short u16;
typedef unsigned int u32;

extern u16 gVramBankState[];
extern u32 disableBankForX_(u16 *held);

u32 func_02043820(void) {
    return disableBankForX_(gVramBankState);
}
