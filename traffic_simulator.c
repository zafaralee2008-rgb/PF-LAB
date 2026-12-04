#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 20
#define MAX_CARS 100
#define AMBULANCE_CHANCE 8
#define FIXED_GREEN 10
#define MIN_GREEN 5
#define MAX_GREEN 15

struct Vehicle {
    int row;
    int col;
    char dir;
    int isAmbulance;
    int waitTime;
    int active;
};

char grid[SIZE][SIZE];
struct Vehicle cars[MAX_CARS];

void delay(int ms)
{
    clock_t start = clock();
    while ((clock() - start) * 1000 / CLOCKS_PER_SEC < ms)
    {
    }
}

/* ===================== PART 1: HUZI ===================== */

void buildRoad()
{
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            if (r == 9 || r == 10 || c == 9 || c == 10)
            {
                grid[r][c] = '.';
            }
            else
            {
                grid[r][c] = '#';
            }
        }
    }
}

void putCarsOnGrid()
{
    buildRoad();

    for (int i = 0; i < MAX_CARS; i++)
    {
        if (cars[i].active == 1)
        {
            if (cars[i].isAmbulance == 1)
            {
                grid[cars[i].row][cars[i].col] = 'A';
            }
            else
            {
                grid[cars[i].row][cars[i].col] = 'C';
            }
        }
    }
}

void showScreen(char title[], int tick, int nsGreen, int passed, int totalWait)
{
    char nsLight[10];
    char ewLight[10];

    if (nsGreen == 1)
    {
        strcpy(nsLight, "GREEN");
        strcpy(ewLight, "RED  ");
    }
    else
    {
        strcpy(nsLight, "RED  ");
        strcpy(ewLight, "GREEN");
    }

    system("cls || clear");
    printf("====================================================\n");
    printf("  %s  |  Tick: %d\n", title, tick);
    printf("  North-South Light: %s  |  East-West Light: %s\n", nsLight, ewLight);
    printf("  Cars Passed: %d          |  Total Wait Time: %d\n", passed, totalWait);
    printf("====================================================\n");

    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            printf("%c ", grid[r][c]);
        }
        printf("\n");
    }
    printf("C = Car | A = Ambulance | . = Road | # = Building\n");
}

// PART 2: ZAFAR 

/*
   South cars use column 9 and start at row 0
   North cars use column 10 and start at row 19
   East cars use row 10 and start at column 0
   West cars use row 9 and start at column 19
*/

int isCellTaken(int row, int col)
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        if (cars[i].active == 1 && cars[i].row == row && cars[i].col == col)
        {
            return 1;
        }
    }
    return 0;
}

int isStoppedAtRed(struct Vehicle car, int nsGreen)
{
    if (car.dir == 'S' && car.row == 8 && nsGreen == 0) return 1;
    if (car.dir == 'N' && car.row == 11 && nsGreen == 0) return 1;
    if (car.dir == 'E' && car.col == 8 && nsGreen == 1) return 1;
    if (car.dir == 'W' && car.col == 11 && nsGreen == 1) return 1;
    return 0;
}

int distanceCovered(struct Vehicle car)
{
    if (car.dir == 'S') return car.row;
    if (car.dir == 'N') return (SIZE - 1) - car.row;
    if (car.dir == 'E') return car.col;
    return (SIZE - 1) - car.col;
}

void spawnCars(int spawnChance)
{
    char dirs[4] = {'S', 'N', 'E', 'W'};
    int startRow[4] = {0, 19, 10, 9};
    int startCol[4] = {9, 10, 0, 19};

    for (int lane = 0; lane < 4; lane++)
    {
        int roll = rand() % 100;
        int ambulanceRoll = rand() % 100;

        if (roll < spawnChance && isCellTaken(startRow[lane], startCol[lane]) == 0)
        {
            for (int i = 0; i < MAX_CARS; i++)
            {
                if (cars[i].active == 0)
                {
                    cars[i].row = startRow[lane];
                    cars[i].col = startCol[lane];
                    cars[i].dir = dirs[lane];
                    cars[i].waitTime = 0;
                    cars[i].active = 1;

                    if (ambulanceRoll < AMBULANCE_CHANCE)
                    {
                        cars[i].isAmbulance = 1;
                    }
                    else
                    {
                        cars[i].isAmbulance = 0;
                    }
                    break;
                }
            }
        }
    }
}

void moveCars(int nsGreen, int *passed, int *totalWait)
{
    int moved[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++)
    {
        moved[i] = 0;
    }

    for (int step = 0; step < MAX_CARS; step++)
    {
        int front = -1;
        int highest = -1;

        for (int i = 0; i < MAX_CARS; i++)
        {
            if (cars[i].active == 1 && moved[i] == 0)
            {
                int d = distanceCovered(cars[i]);
                if (d > highest)
                {
                    highest = d;
                    front = i;
                }
            }
        }

        if (front == -1)
        {
            break;
        }
        moved[front] = 1;

        int nextRow = cars[front].row;
        int nextCol = cars[front].col;

        if (cars[front].dir == 'S') nextRow++;
        if (cars[front].dir == 'N') nextRow--;
        if (cars[front].dir == 'E') nextCol++;
        if (cars[front].dir == 'W') nextCol--;

        if (nextRow < 0 || nextRow >= SIZE || nextCol < 0 || nextCol >= SIZE)
        {
            cars[front].active = 0;
            (*passed)++;
        }
        else if (isStoppedAtRed(cars[front], nsGreen) == 1 || isCellTaken(nextRow, nextCol) == 1)
        {
            cars[front].waitTime++;
            (*totalWait)++;
        }
        else
        {
            cars[front].row = nextRow;
            cars[front].col = nextCol;
        }
    }
}

/* ===================== PART 3: ABDULLAH ===================== */

void readConfig(int *spawnChance, int *maxTicks)
{
    *spawnChance = 35;
    *maxTicks = 40;

    FILE *fp = fopen("config.txt", "r");
    if (fp != NULL)
    {
        char name[30];
        int value;

        while (fscanf(fp, "%s %d", name, &value) == 2)
        {
            if (strcmp(name, "SPAWN_RATE") == 0 && value >= 0 && value <= 100)
            {
                *spawnChance = value;
            }
            else if (strcmp(name, "MAX_TICKS") == 0 && value > 0)
            {
                *maxTicks = value;
            }
        }
        fclose(fp);
    }
}

int isApproaching(struct Vehicle car)
{
    if (car.dir == 'S' && car.row <= 8) return 1;
    if (car.dir == 'N' && car.row >= 11) return 1;
    if (car.dir == 'E' && car.col <= 8) return 1;
    if (car.dir == 'W' && car.col >= 11) return 1;
    return 0;
}

int controlSignal(int nsGreen, int *greenTime)
{
    int nsQueue = 0, ewQueue = 0;
    int nsAmbulance = 0, ewAmbulance = 0;

    for (int i = 0; i < MAX_CARS; i++)
    {
        if (cars[i].active == 1 && isApproaching(cars[i]) == 1)
        {
            if (cars[i].dir == 'N' || cars[i].dir == 'S')
            {
                nsQueue++;
                if (cars[i].isAmbulance == 1) nsAmbulance = 1;
            }
            else
            {
                ewQueue++;
                if (cars[i].isAmbulance == 1) ewAmbulance = 1;
            }
        }
    }

    int greenQueue, redQueue, greenAmbulance, redAmbulance;

    if (nsGreen == 1)
    {
        greenQueue = nsQueue;
        redQueue = ewQueue;
        greenAmbulance = nsAmbulance;
        redAmbulance = ewAmbulance;
    }
    else
    {
        greenQueue = ewQueue;
        redQueue = nsQueue;
        greenAmbulance = ewAmbulance;
        redAmbulance = nsAmbulance;
    }

    int switchLight = 0;

    if (redAmbulance == 1 && greenAmbulance == 0 && *greenTime >= 2)
    {
        switchLight = 1;
    }
    else if (greenAmbulance == 0 && *greenTime >= MIN_GREEN && redQueue > greenQueue)
    {
        switchLight = 1;
    }
    else if (greenAmbulance == 0 && *greenTime >= MAX_GREEN && redQueue > 0)
    {
        switchLight = 1;
    }

    if (switchLight == 1)
    {
        *greenTime = 0;
        if (nsGreen == 1)
        {
            return 0;
        }
        else
        {
            return 1;
        }
    }

    return nsGreen;
}

void saveResults(int fixedPassed, int fixedWait, int adaptivePassed, int adaptiveWait)
{
    FILE *fp = fopen("results.csv", "w");
    if (fp == NULL)
    {
        printf("Could not create results.csv\n");
        return;
    }

    float fixedAvg = 0;
    if (fixedPassed > 0)
    {
        fixedAvg = (float)fixedWait / fixedPassed;
    }

    float adaptiveAvg = 0;
    if (adaptivePassed > 0)
    {
        adaptiveAvg = (float)adaptiveWait / adaptivePassed;
    }

    fprintf(fp, "ControlMode,CarsPassed,TotalWaitTicks,AverageWaitPerCar\n");
    fprintf(fp, "FixedTimer,%d,%d,%.2f\n", fixedPassed, fixedWait, fixedAvg);
    fprintf(fp, "Adaptive,%d,%d,%.2f\n", adaptivePassed, adaptiveWait, adaptiveAvg);
    fclose(fp);
}

/* ===================== MAIN ENGINE AND MENU: HUZI ===================== */

void runSimulation(int adaptive, int spawnChance, int maxTicks, int sameSeed, int *outPassed, int *outWait)
{
    if (sameSeed == 1)
    {
        srand(42);
    }
    else
    {
        srand((unsigned int)time(NULL));
    }

    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].active = 0;
    }
    buildRoad();

    char title[35];
    if (adaptive == 1)
    {
        strcpy(title, "ADAPTIVE TRAFFIC CONTROL");
    }
    else
    {
        strcpy(title, "FIXED-TIMER TRAFFIC CONTROL");
    }

    int nsGreen = 1;
    int greenTime = 0;
    int passed = 0;
    int totalWait = 0;

    for (int tick = 1; tick <= maxTicks; tick++)
    {
        greenTime++;

        if (adaptive == 1)
        {
            nsGreen = controlSignal(nsGreen, &greenTime);
        }
        else if (greenTime >= FIXED_GREEN)
        {
            if (nsGreen == 1)
            {
                nsGreen = 0;
            }
            else
            {
                nsGreen = 1;
            }
            greenTime = 0;
        }

        spawnCars(spawnChance);
        moveCars(nsGreen, &passed, &totalWait);
        putCarsOnGrid();
        showScreen(title, tick, nsGreen, passed, totalWait);
        delay(200);
    }

    *outPassed = passed;
    *outWait = totalWait;
}

int main()
{
    int spawnChance, maxTicks;
    int choice = 0;

    readConfig(&spawnChance, &maxTicks);

    printf("====================================================\n");
    printf("     ADAPTIVE TRAFFIC LIGHT SIMULATOR (C)\n");
    printf("====================================================\n");
    printf("Settings loaded -> Spawn Chance: %d%% | Total Ticks: %d\n\n", spawnChance, maxTicks);
    printf("1. Live Demo: Fixed-Timer Mode\n");
    printf("2. Live Demo: Adaptive Mode\n");
    printf("3. Benchmark: Compare Both and Save results.csv\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", &choice);

    int fixedPassed = 0, fixedWait = 0;
    int adaptivePassed = 0, adaptiveWait = 0;

    if (choice == 1)
    {
        runSimulation(0, spawnChance, maxTicks, 0, &fixedPassed, &fixedWait);
    }
    else if (choice == 2)
    {
        runSimulation(1, spawnChance, maxTicks, 0, &adaptivePassed, &adaptiveWait);
    }
    else if (choice == 3)
    {
        runSimulation(0, spawnChance, maxTicks, 1, &fixedPassed, &fixedWait);
        runSimulation(1, spawnChance, maxTicks, 1, &adaptivePassed, &adaptiveWait);
        saveResults(fixedPassed, fixedWait, adaptivePassed, adaptiveWait);

        printf("\n================ FINAL BENCHMARK SUMMARY ================\n");
        printf("Fixed-Timer : Cars Passed = %d | Total Wait = %d\n", fixedPassed, fixedWait);
        printf("Adaptive    : Cars Passed = %d | Total Wait = %d\n", adaptivePassed, adaptiveWait);
        printf("Results saved to results.csv\n");
    }
    else
    {
        printf("Invalid choice\n");
    }

    return 0;
}