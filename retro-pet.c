#include <PalmOS.h>

static void DrawPixelPet(Int16 centerX, Int16 centerY)
{
    RectangleType rect;
    
    // Main body (large rounded blob)
    // rect.topLeft.x = centerX - 8;
    // rect.topLeft.y = centerY - 2;
    // rect.extent.x = 16;
    // rect.extent.y = 4;
    // WinDrawRectangle(&rect, 0);

    // Head - upper part
    rect.topLeft.x = centerX - 6;
    rect.topLeft.y = centerY - 13;
    rect.extent.x = 12;
    rect.extent.y = 2;
    WinDrawRectangle(&rect, 0);

    // Head - main part
    rect.topLeft.x = centerX - 8;
    rect.topLeft.y = centerY - 11;
    rect.extent.x = 16;
    rect.extent.y = 4;
    WinDrawRectangle(&rect, 0);

    // Mouth
    rect.topLeft.x = centerX - 6;
    rect.topLeft.y = centerY - 3;
    rect.extent.x = 8;
    rect.extent.y = 2;
    WinDrawRectangle(&rect, 0);

    // Left eye
    rect.topLeft.x = centerX - 10;
    rect.topLeft.y = centerY - 6;
    rect.extent.x = 2;
    rect.extent.y = 3;
    WinDrawRectangle(&rect, 0);
    
    // Right eye
    rect.topLeft.x = centerX + 8;
    rect.topLeft.y = centerY - 6;
    rect.extent.x = 2;
    rect.extent.y = 3;
    WinDrawRectangle(&rect, 0);
    
    // Left arm
    rect.topLeft.x = centerX - 11;
    rect.topLeft.y = centerY + 2;
    rect.extent.x = 3;
    rect.extent.y = 6;
    WinDrawRectangle(&rect, 0);
    
    // Right arm
    rect.topLeft.x = centerX + 8;
    rect.topLeft.y = centerY + 2;
    rect.extent.x = 3;
    rect.extent.y = 6;
    WinDrawRectangle(&rect, 0);
    
    // Left foot
    rect.topLeft.x = centerX - 6;
    rect.topLeft.y = centerY + 11;
    rect.extent.x = 4;
    rect.extent.y = 3;
    WinDrawRectangle(&rect, 0);
    
    // Right foot
    rect.topLeft.x = centerX + 2;
    rect.topLeft.y = centerY + 11;
    rect.extent.x = 4;
    rect.extent.y = 3;
    WinDrawRectangle(&rect, 0);
}

UInt32 PilotMain(UInt16 cmd, MemPtr cmdPBP,
                 UInt16 launchFlags)
{
    EventType event;

    if (cmd == sysAppLaunchCmdNormalLaunch)
    {
        WinEraseWindow();
        
        // Draw the pixelated pet in the center
        DrawPixelPet(80, 100);

        do
        {
            EvtGetEvent(&event, evtWaitForever);
            SysHandleEvent(&event);
        }
        while (event.eType != appStopEvent);
    }

    return 0;
}
