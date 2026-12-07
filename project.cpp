
#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

// Function to draw a five-point star
void drawStar(int x, int y, int size)
{
    int points[20];

    for(int i = 0; i < 10; i++)
    {
        double angle = -90 + i * 36;
        int r;

        if(i % 2 == 0)
            r = size;
        else
            r = size / 2;

        points[i * 2] =
            x + r * cos(angle * 3.14159 / 180);

        points[i * 2 + 1] =
            y + r * sin(angle * 3.14159 / 180);
    }

    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    fillpoly(10, points);
}

// Function to draw the player
void drawPlayer(int height)
{
    setcolor(WHITE);

    // Head
    circle(100, height - 120, 25);

    // Body
    line(100, height - 95, 100, height - 50);

    // Hands
    line(100, height - 85, 130, height - 65);
    line(100, height - 85, 75, height - 65);

    // Legs
    line(100, height - 50, 75, height - 15);
    line(100, height - 50, 125, height - 15);
}

// Function to draw the target pad
void drawTarget(int width, int height)
{
    int targetX = width - 130;
    int targetY = height - 100;

    // Target outer ring
    setcolor(YELLOW);
    circle(targetX, targetY, 55);

    // Inner target rings
    circle(targetX, targetY, 45);
    circle(targetX, targetY, 25);
    circle(targetX, targetY, 10);
}

// Function to draw background
void drawBackground(int width, int height)
{
    setbkcolor(BLACK);
    cleardevice();

    // Title
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

    outtextxy(width / 2 - 190, 40,
              "STAR THROWING ON THE PAD");

    // Ground
    setcolor(GREEN);
    line(0, height - 60, width, height - 60);

    // Draw player
    drawPlayer(height);

    // Draw target
    drawTarget(width, height);
}

int main()
{
    int gd = DETECT, gm;

    initgraph(&gd, &gm, "");

    int width = getmaxx();
    int height = getmaxy();

    // Star starting position (player's hand)
    int startX = 130;
    int startY = height - 65;

    // Target center position
    int targetX = width - 130;
    int targetY = height - 100;

    // Star throwing animation
    for(int throwCount = 0; throwCount < 5; throwCount++)
    {
        for(int step = 0; step <= 100; step++)
        {
            // Redraw background
            drawBackground(width, height);

            float t = step / 100.0;

            // Horizontal movement
            int x = startX + (targetX - startX) * t;

            // Curved throwing trajectory
            int y = startY + (targetY - startY) * t
                    - 120 * 4 * t * (1 - t);

            // Draw moving star
            drawStar(x, y, 15);

            delay(20);
        }

        // Target hit message
        setcolor(LIGHTGREEN);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

        outtextxy(width / 2 - 90, height - 30,
                  "TARGET HIT!");

        delay(700);
    }

    // Final screen
    cleardevice();

    setbkcolor(BLACK);

    setcolor(YELLOW);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

    outtextxy(width / 2 - 150, height / 2,
              "GAME COMPLETED!");

    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);

    outtextxy(width / 2 - 100, height / 2 + 50,
              "Press any key to exit");

    getch();

    closegraph();

    return 0;
}
