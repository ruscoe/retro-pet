#include <PalmOS.h>

UInt32 PilotMain(UInt16 cmd, MemPtr cmdPBP,
                 UInt16 launchFlags)
{
    EventType event;

    if (cmd == sysAppLaunchCmdNormalLaunch)
    {
        WinEraseWindow();
        WinDrawChars("Hello, world!", 13, 10, 60);
        WinDrawChars("Retro Ruscoe", 12, 10, 80);

        do
        {
            EvtGetEvent(&event, evtWaitForever);
            SysHandleEvent(&event);
        }
        while (event.eType != appStopEvent);
    }

    return 0;
}
