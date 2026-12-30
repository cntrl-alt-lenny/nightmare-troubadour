#include "../game/ov020_command.h"

extern void Ov020_AdvanceStoredCommandStub(void);

void Ov020_QueueStoredCommands(int allCommands) {
    Ov020Command *command;

    if (Ov020_IsAtEndOfStoredCommandsStub()) {
        return;
    }
    do {
        command = Ov020_GetStoredCommandStub();
        Ov020_AppendStoredCommand(command->p, command->a, command->b, command->c);
        Ov020_AdvanceStoredCommandStub();
        if (allCommands == 0) {
            return;
        }
    } while (Ov020_IsAtEndOfStoredCommandsStub() == 0);
}
