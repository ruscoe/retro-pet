#include <PalmOS.h>

static void DrawButton(Int16 x, Int16 y, Int16 width,
                       Int16 height, char *label)
{
    RectangleType rect;
    Int16 textX, textY;

    // Draw button border
    rect.topLeft.x = x;
    rect.topLeft.y = y;
    rect.extent.x = width;
    rect.extent.y = height;

    WinDrawRectangleFrame(roundFrame, &rect);

    // Center the button text
    textX = x + (width - FntCharsWidth(label, StrLen(label))) / 2;
    textY = y + (height - FntCharHeight()) / 2;

    WinDrawChars(label, StrLen(label), textX, textY);
}

static void DrawFullnessBar(Int16 x, Int16 y, Int16 height,
                           Int16 fullnessPercent)
{
    RectangleType rect;
    Int16 filledHeight;

    // Clear the bar
    rect.topLeft.x = x;
    rect.topLeft.y = y;
    rect.extent.x = 8;
    rect.extent.y = height;

    WinEraseRectangle(&rect, 0);

    // Draw the border
    WinDrawRectangleFrame(simpleFrame, &rect);

    // Calculate the filled height
    filledHeight = (height * fullnessPercent) / 100;

    // Draw the filled portion from bottom to top
    if (filledHeight > 0)
    {
        rect.topLeft.x = x + 1;
        rect.topLeft.y = y + height - filledHeight;
        rect.extent.x = 6;
        rect.extent.y = filledHeight;

        WinDrawRectangle(&rect, 0);
    }
}

static void DrawPixelPet(Int16 centerX, Int16 centerY)
{
    RectangleType rect;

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

static void DrawGameScreen(Int16 fullnessPercent)
{
    WinEraseWindow();

    // Draw title
    WinDrawChars("Retro Pet", 9, 56, 10);
    WinDrawChars("By Retro Ruscoe", 15, 40, 20);

    // Draw fullness bar
    DrawFullnessBar(5, 35, 60, fullnessPercent);

    // Draw pet
    DrawPixelPet(80, 80);

    // Draw feed button
    DrawButton(60, 120, 40, 12, "FEED ME");
}

UInt32 PilotMain(UInt16 cmd, MemPtr cmdPBP,
                 UInt16 launchFlags)
{
    EventType event;

    Int16 fullnessPercent = 50;
    Int16 tapX;
    Int16 tapY;

    UInt32 lastFullnessTick;
    UInt32 currentTick;
    UInt32 fullnessInterval;

    if (cmd == sysAppLaunchCmdNormalLaunch)
    {
        // Set fullness decay interval to five seconds
        fullnessInterval = (UInt32)SysTicksPerSecond() * 5;

        // Initialize the timer
        lastFullnessTick = TimGetTicks();

        // Draw the initial game screen
        DrawGameScreen(fullnessPercent);

        do
        {
            // Wait for an event, waking up periodically
            EvtGetEvent(&event, SysTicksPerSecond() / 10);

            // Get the current system tick count
            currentTick = TimGetTicks();

            // Reduce fullness every five seconds
            while (currentTick - lastFullnessTick >= fullnessInterval)
            {
                lastFullnessTick += fullnessInterval;

                if (fullnessPercent > 0)
                {
                    fullnessPercent -= 10;

                    if (fullnessPercent < 0)
                    {
                        fullnessPercent = 0;
                    }

                    // Redraw the fullness bar
                    DrawFullnessBar(5, 35, 60, fullnessPercent);
                }
            }

            // Handle button presses
            if (event.eType == penDownEvent)
            {
                tapX = event.screenX;
                tapY = event.screenY;

                // Check if the FEED ME button was pressed
                if (tapX >= 60 && tapX <= 100 &&
                    tapY >= 120 && tapY <= 132)
                {
                    // Feed the pet
                    fullnessPercent += 10;

                    if (fullnessPercent > 100)
                    {
                        fullnessPercent = 100;
                    }

                    // Redraw the fullness bar
                    DrawFullnessBar(5, 35, 60, fullnessPercent);
                }
            }

            SysHandleEvent(&event);
        }
        while (event.eType != appStopEvent);
    }

    return 0;
}
