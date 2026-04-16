#include <graphics.h>
#include <stdio.h>
#include <conio.h>

#define MAX 5

int blocks[MAX] = {100, 500, 200, 300, 600};
int allocated[MAX] = {0};
int lastIndex = 0;

// DRAW MEMORY
void drawMemory() {
    int i, x, y, width;
    char label[20];

    x = 50;
    y = 200;

    for(i = 0; i < MAX; i++) {

        width = blocks[i] / 5;

        if(allocated[i])
            setfillstyle(SOLID_FILL, GREEN);
        else
            setfillstyle(SOLID_FILL, DARKGRAY);

        bar(x, y, x + width, y + 70);
        rectangle(x, y, x + width, y + 70);

        sprintf(label, "%d", blocks[i]);
        outtextxy(x + width/4, y - 20, label);

        x += width + 10;
    }
}

// UI
void drawUI() {
    setcolor(WHITE);
    outtextxy(200, 40, "MEMORY ALLOCATION VISUALIZATION");

    outtextxy(50, 350, "Blue: Checking");
    outtextxy(200, 350, "Red: Rejected");
    outtextxy(350, 350, "Green: Allocated");
}

// PROCESS ANIMATION
void animateProcess(int startX, int endX, int size) {
    int i, width, y;

    width = size / 5;
    y = 120;

    for(i = startX; i <= endX; i += 5) {
        setfillstyle(SOLID_FILL, CYAN);
        bar(i, y, i + width, y + 40);
        delay(30);

        setfillstyle(SOLID_FILL, BLACK);
        bar(i, y, i + width, y + 40);
    }
}

// FRAGMENTATION
void showFragment(int frag) {
    char msg[50];
    sprintf(msg, "Internal Fragmentation: %d", frag);
    outtextxy(200, 80, msg);
}

// FIRST FIT
void firstFit(int process) {
    int i, x, j, width, frag;

    for(i = 0; i < MAX; i++) {

        x = 50;
        for(j = 0; j < i; j++)
            x += (blocks[j]/5) + 10;

        width = blocks[i] / 5;

        setfillstyle(SOLID_FILL, BLUE);
        bar(x, 200, x + width, 270);
        delay(400);

        if(!allocated[i] && blocks[i] >= process) {

            animateProcess(50, x, process);

            frag = blocks[i] - process;

            setfillstyle(SOLID_FILL, GREEN);
            bar(x, 200, x + width, 270);

            allocated[i] = 1;

            if(frag > 0)
                showFragment(frag);

            outtextxy(200, 60, "First Fit Selected");
            return;
        }

        setfillstyle(SOLID_FILL, RED);
        bar(x, 200, x + width, 270);
        delay(200);

        setfillstyle(SOLID_FILL, DARKGRAY);
        bar(x, 200, x + width, 270);
    }

    outtextxy(200, 60, "External Fragmentation!");
}

// BEST FIT
void bestFit(int process) {
    int i, best, x, j, frag;

    best = -1;

    for(i = 0; i < MAX; i++) {
        if(!allocated[i] && blocks[i] >= process) {
            if(best == -1 || blocks[i] < blocks[best])
                best = i;
        }
    }

    if(best != -1) {

        x = 50;
        for(j = 0; j < best; j++)
            x += (blocks[j]/5) + 10;

        animateProcess(50, x, process);

        frag = blocks[best] - process;

        setfillstyle(SOLID_FILL, GREEN);
        bar(x, 200, x + blocks[best]/5, 270);

        allocated[best] = 1;

        if(frag > 0)
            showFragment(frag);

        outtextxy(200, 60, "Best Fit Selected");
    }
    else
        outtextxy(200, 60, "External Fragmentation!");
}

// WORST FIT
void worstFit(int process) {
    int i, worst, x, j, frag;

    worst = -1;

    for(i = 0; i < MAX; i++) {
        if(!allocated[i] && blocks[i] >= process) {
            if(worst == -1 || blocks[i] > blocks[worst])
                worst = i;
        }
    }

    if(worst != -1) {

        x = 50;
        for(j = 0; j < worst; j++)
            x += (blocks[j]/5) + 10;

        animateProcess(50, x, process);

        frag = blocks[worst] - process;

        setfillstyle(SOLID_FILL, GREEN);
        bar(x, 200, x + blocks[worst]/5, 270);

        allocated[worst] = 1;

        if(frag > 0)
            showFragment(frag);

        outtextxy(200, 60, "Worst Fit Selected");
    }
    else
        outtextxy(200, 60, "External Fragmentation!");
}

// NEXT FIT
void nextFit(int process) {
    int i, count, x, j, frag;

    count = 0;
    i = lastIndex;

    while(count < MAX) {

        if(!allocated[i] && blocks[i] >= process) {

            x = 50;
            for(j = 0; j < i; j++)
                x += (blocks[j]/5) + 10;

            animateProcess(50, x, process);

            frag = blocks[i] - process;

            setfillstyle(SOLID_FILL, GREEN);
            bar(x, 200, x + blocks[i]/5, 270);

            allocated[i] = 1;
            lastIndex = i;

            if(frag > 0)
                showFragment(frag);

            outtextxy(200, 60, "Next Fit Selected");
            return;
        }

        i = (i + 1) % MAX;
        count++;
    }

    outtextxy(200, 60, "External Fragmentation!");
}

// MAIN
int main() {
    int gd = DETECT, gm;
    int choice, process;

    initgraph(&gd, &gm, "C:\\TURBOC3\\BGI");

    printf("Enter process size: ");
    scanf("%d", &process);

    printf("\n1.First Fit\n2.Best Fit\n3.Worst Fit\n4.Next Fit\nChoice: ");
    scanf("%d", &choice);

    cleardevice();
    drawUI();
    drawMemory();

    switch(choice) {
        case 1: firstFit(process); break;
        case 2: bestFit(process); break;
        case 3: worstFit(process); break;
        case 4: nextFit(process); break;
        default: outtextxy(200,60,"Invalid Choice");
    }

    getch();
    closegraph();
    return 0;
}