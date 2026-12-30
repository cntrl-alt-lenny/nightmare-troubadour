#include "../game/ov015_entry.h"
#include "../game/ov000_shared.h"

extern u8 func_ov015_0227b84c(Ov015Entry *entry);
extern void func_ov015_0227b830(Ov015Entry *self, u32 value);
extern void func_02018808(int id);

void func_ov015_022787d4(void) {
    Ov015Entry *entry = &data_ov015_022822c4[data_ov015_02282348.unk4D5];
    int value;

    if (entry == 0) {
        return;
    }
    value = func_ov015_0227b84c(entry);
    func_ov015_0227b830(entry, 1);
    switch (entry->unk21) {
    case 3:
        func_02018808(0x34);
        return;
    case 2:
        func_02018808(0x33);
        return;
    case 1:
        func_02018808(0x32);
        return;
    case 6:
        func_02018808(0x35);
        return;
    case 7:
        func_02018808(0x36);
        return;
    case 8:
        func_02018808(0x37);
        return;
    case 9:
        func_02018808(0x38);
        return;
    case 10:
        func_02018808(0x39);
        return;
    case 11:
        func_02018808(0x3a);
        return;
    case 5:
        func_02018808(0x31);
        return;
    }
    if (value == 0) {
        func_02018808(0x3b);
        return;
    }
    func_02018808(value);
}
