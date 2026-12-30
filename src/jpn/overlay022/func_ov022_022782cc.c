#include "../game/ov022_shared.h"
#include "../game/save.h"
#include "../game/named_deck.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    NamedDeck unk4;
} UnkPacket;

extern BOOL Wireless_IsConnected(void);
extern BOOL Wireless_IsBusy(void);
extern int Wireless_GetState(void);
extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern int func_ov022_02278abc(void);
extern void func_ov022_02278c30(void);
extern void func_ov022_022783e4(void);
extern void func_ov022_02273e14(void);

int func_ov022_022782cc(void) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;
    UnkPacket packet;

    data_ov022_0227db84.unk190 = -1;
    if (!Wireless_IsConnected()) {
        scene->unk40 = 0;
        scene->unk48 = 0;
        scene->unk70 = 0;
    } else if (!func_ov022_02278abc() && !Wireless_IsBusy()) {
        switch (scene->unk48) {
        case 9:
            switch (Wireless_GetState()) {
            case 3:
            case 4:
                func_ov022_02278c30();
                break;
            }
            break;
        case 10:
            switch (Wireless_GetState()) {
            case 3:
                if (scene->unk60 != 0) {
                    packet.unk0 = 6;
                    packet.unk2 = gSave.nameLanguage;
                    func_02011e58(0, &packet.unk4);
                    Wireless_Send(3, &packet, sizeof(packet));
                    scene->unk48++;
                }
                break;
            case 4:
                break;
            }
            break;
        case 11:
            Wireless_GetState();
            break;
        }
    }
    func_ov022_022783e4();
    func_ov022_02273e14();
    return 0;
}
