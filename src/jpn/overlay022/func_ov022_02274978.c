#include <nitro/mi.h>
#include "../game/ov022_shared.h"
#include "../game/shared_scene.h"
#include "../game/main_shared.h"

/* This sends 0x1a bytes with three leading halfwords. The shared PlayerPacket occupies 0x56 bytes. */
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    char unk6[0x14];
} PlayerPacket;

extern Main_020974a8 data_02095b88;
extern char data_02093402[];

extern void Wireless_ClearReceived(void);
extern int func_ov022_02274bc0(void);
extern BOOL Wireless_IsBusy(void);
extern void func_02019a1c(void);
extern void func_ov022_02275bcc(void);
extern void func_ov022_022765fc(int arg0);
extern int Wireless_GetState(void);
extern void func_020199a0(void);
extern void func_ov022_0227578c(void);
extern int Wireless_CountParents(void);
extern void func_ov022_02275e98(void);
extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern void func_ov022_022764d4(int arg0, int arg1);
extern void func_ov022_02274c64(void);
extern void func_ov022_02273e14(void);

int func_ov022_02274978(void) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;

    if (scene->unk48 == 0) {
        Wireless_ClearReceived();
    }
    if (func_ov022_02274bc0() == 0 && Wireless_IsBusy() == 0) {
        switch (scene->unk48) {
        case 0:
            scene->unk9c[scene->unk6c % 4].unk0 = 4;
            func_02019a1c();
            func_ov022_02275bcc();
            func_ov022_022765fc(0);
            break;
        case 1:
            switch (Wireless_GetState()) {
            case 0:
                scene->unk54++;
                if (scene->unk54 >= 8) {
                    scene->unk54 = 0;
                    func_020199a0();
                }
                break;
            case 1:
                scene->unk48 = 0;
                break;
            case 2:
                func_ov022_0227578c();
                break;
            }
            if (Wireless_CountParents() != 0) {
                func_ov022_022765fc(2);
            } else {
                func_ov022_022765fc(1);
            }
            break;
        case 2:
            switch (Wireless_GetState()) {
            case 3:
                func_ov022_02275e98();
                func_ov022_022765fc(3);
                break;
            case 4: {
                PlayerPacket packet;

                packet.unk0 = 0;
                packet.unk2 = data_02095b88.unkf4;
                packet.unk4 = gSharedState.nameLanguages[1];
                MIi_CpuCopy16(data_02093402, packet.unk6, sizeof(packet.unk6));
                Wireless_Send(2, &packet, sizeof(packet));
                func_ov022_022764d4(5, 0);
                scene->unk48++;
                break;
            }
            case 0:
            case 1:
            case 2:
                scene->unk48 = 0;
                break;
            }
            break;
        case 3:
            switch (Wireless_GetState()) {
            case 3:
                func_ov022_02275e98();
                break;
            case 4:
                switch (scene->unk5c) {
                case 1:
                    scene->unk40 = 1;
                    scene->unk48++;
                    break;
                case 2:
                    func_02019a1c();
                    scene->unk48 = 0;
                    break;
                }
                func_ov022_022765fc(4);
                break;
            case 0:
            case 1:
            case 2:
                scene->unk48 = 0;
                break;
            }
            break;
        }
    }
    func_ov022_02274c64();
    func_ov022_02273e14();
    return 0;
}
