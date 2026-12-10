// Group 08 | Arfa Ahnaf Wahyumoro (2606778190), Muhammad Faruq Ramadhan (2606730190), Hilqim Hammam (2606778846), Jana Yahya Zakarya Mohamed Elshafee (2606818774)

// Blender simulator, final project for Basic Programming in C
// Each member writes only inside their own section (marked with =====).

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ===================== LIMITS (design section 4) =====================

#define NAME_LENGTH     30
#define MAX_HISTORY     50      // size of the usage history array
#define MIN_SPEED       1
#define MAX_SPEED       3
#define MIN_TIMER       1       // seconds
#define MAX_TIMER       120     // seconds
#define OVERHEAT_LIMIT  60      // more than this many seconds nonstop = overheat
#define COOLDOWN_TIME   30      // seconds of rest after an overheat
#define PULSE_TIME      2       // seconds per pulse
#define PULSE_SPEED     3
#define POWER_WATT      400

// ===================== ENUMS =====================

typedef enum {
    MODE_OFF,
    MODE_READY,
    MODE_SPINNING,
    MODE_PULSE,
    MODE_SAFETY
} Mode;

typedef enum {
    SAFE,
    LID_NOT_ATTACHED,
    MOTOR_OVERHEAT
} SafetyStatus;

// ===================== STRUCTS =====================

// The appliance state. Only change it through the functions below.
typedef struct {
    char name[NAME_LENGTH];     // "Blender"
    int powerWatt;              // 400
    Mode mode;                  // current mode
    int speed;                  // 1 to 3
    int remainingTime;          // seconds left on the timer
    int lidAttached;            // 1 = lid on, 0 = lid off
    int continuousSeconds;      // seconds spun since the last stop
    int cooldownLeft;           // seconds until an overheat stop clears
    SafetyStatus safety;        // why the blender stopped, or SAFE
} Blender;

// One past run, stored in the history array.
typedef struct {
    Mode mode;                  // MODE_SPINNING or MODE_PULSE
    int speed;
    int duration;               // seconds the run lasted
} UsageRecord;

// Mode and safety names stored as strings, in the same order as the enums
const char *MODE_NAMES[] = { "Off", "Ready", "Spinning", "Pulse", "Safety stop" };
const char *SAFETY_NAMES[] = { "Safe", "Lid not attached", "Motor overheated" };

// ===================== FUNCTION PROTOTYPES (design section 5) =====================

// Arfa
void displayStatus(const Blender *b);
int  readIntInRange(const char *prompt, int min, int max);

// Jana
void initBlender(Blender *b);
void togglePower(Blender *b, UsageRecord hist[], int *count);
void toggleLid(Blender *b, UsageRecord hist[], int *count);

// Faruq
int  setSpeed(Blender *b, int speed);
int  setTimer(Blender *b, int seconds);
void showHistory(const UsageRecord hist[], int count, int powerWatt);

// Hilqim
int  checkSafety(Blender *b);
int  startBlending(Blender *b, int isPulse);
void stopBlender(Blender *b, UsageRecord hist[], int *count);
void tickOneSecond(Blender *b, UsageRecord hist[], int *count);
int  addHistory(UsageRecord hist[], int *count, Mode mode, int speed, int duration);

// ===================== MAIN (Arfa) =====================

int main(void)
{
    Blender blender = {0};              // every field starts at zero
    UsageRecord history[MAX_HISTORY];   // past runs
    int historyCount = 0;               // how many records are filled
    int choice;
    int value;
    int running = 1;

    initBlender(&blender);

    printf("=== Blender Simulator (Group 08) ===\n");

    while (running) {
        displayStatus(&blender);
        choice = readIntInRange("Choose a button", 0, 9);

        switch (choice) {
        case 1:
            togglePower(&blender, history, &historyCount);
            break;
        case 2:
            toggleLid(&blender, history, &historyCount);
            break;
        case 3:
            value = readIntInRange("New speed", MIN_SPEED, MAX_SPEED);
            setSpeed(&blender, value);
            break;
        case 4:
            value = readIntInRange("Timer in seconds", MIN_TIMER, MAX_TIMER);
            setTimer(&blender, value);
            break;
        case 5:
            startBlending(&blender, 0);     // normal run
            break;
        case 6:
            startBlending(&blender, 1);     // pulse
            break;
        case 7:
            stopBlender(&blender, history, &historyCount);
            break;
        case 8:
            tickOneSecond(&blender, history, &historyCount);
            break;
        case 9:
            showHistory(history, historyCount, blender.powerWatt);
            break;
        case 0:
            // power off first so a running blend is saved to history
            if (blender.mode != MODE_OFF) {
                togglePower(&blender, history, &historyCount);
            }
            printf("Goodbye\n");
            running = 0;
            break;
        }
    }

    return 0;
}

// ===================== ARFA: display and input =====================

// Prints the status line and the list of buttons.
void displayStatus(const Blender *b)
{
    const char *modeText = "Unknown";
    const char *safetyText = "Unknown";

    // check the enum value before using it as an array index
    if (b->mode >= MODE_OFF && b->mode <= MODE_SAFETY) {
        modeText = MODE_NAMES[b->mode];
    }
    if (b->safety >= SAFE && b->safety <= MOTOR_OVERHEAT) {
        safetyText = SAFETY_NAMES[b->safety];
    }

    printf("\n----------------------------------------\n");
    printf(" %s (%d W)\n", b->name, b->powerWatt);
    printf(" Mode: %-12s Speed: %d\n", modeText, b->speed);
    printf(" Time left: %3d s     Spun: %d s\n", b->remainingTime, b->continuousSeconds);
    printf(" Lid: %-15s Safety: %s\n", b->lidAttached ? "attached" : "NOT attached", safetyText);
    if (b->cooldownLeft > 0) {
        printf(" Cooling down: %d s left\n", b->cooldownLeft);
    }
    printf("----------------------------------------\n");
    printf(" 1 Power on/off      2 Lid on/off\n");
    printf(" 3 Set speed (1-3)   4 Set timer (1-120 s)\n");
    printf(" 5 Start             6 Pulse\n");
    printf(" 7 Stop              8 Run one second\n");
    printf(" 9 Show history      0 Exit\n");
}

// Keeps asking until the user types one whole number between min and max.
int readIntInRange(const char *prompt, int min, int max)
{
    char line[100];
    int value;
    char extra;

    while (1) {
        printf("%s (%d-%d): ", prompt, min, max);

        // input ended (e.g. Ctrl+Z on Windows): stop the program
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nInput ended.\n");
            exit(0);
        }

        // accept exactly one number and nothing else on the line
        if (sscanf(line, "%d %c", &value, &extra) != 1) {
            printf("Please enter a number.\n");
        } else if (value < min || value > max) {
            printf("The value must be between %d and %d.\n", min, max);
        } else {
            return value;
        }
    }
}

// ===================== JANA: starting values, power, lid =====================

// Sets every field to its starting value.
void initBlender(Blender *b)
{
    
    strcpy(b->name, "Blender");
    b->powerWatt = POWER_WATT;
    b->mode = MODE_OFF;
    b->speed = MIN_SPEED;
    b->remainingTime = 0;
    b->lidAttached = 1;
    b->continuousSeconds = 0;
    b->cooldownLeft = 0;
    b->safety = SAFE;

}

// Button 1: turns the blender on or off.
void togglePower(Blender *b, UsageRecord hist[], int *count)
{
    if (b->mode == MODE_OFF) {
        b->mode = MODE_READY;
        printf("Blender on.\n");
    } else {
        // save a run that is still going before switching off
        if (b->mode == MODE_SPINNING || b->mode == MODE_PULSE) {
            stopBlender(b, hist, count);
        }
        b->mode = MODE_OFF;
        b->remainingTime = 0;
        b->continuousSeconds = 0;
        printf("Blender off.\n");
    }
}

// Button 2: attaches or removes the lid.
void toggleLid(Blender *b, UsageRecord hist[], int *count)
{
    if (b->lidAttached == 1) {
        b->lidAttached = 0;
        printf("Lid removed.\n");

        // lid removed while running: save the run, then safety stop
        if (b->mode == MODE_SPINNING || b->mode == MODE_PULSE) {
            stopBlender(b, hist, count);
            b->mode = MODE_SAFETY;
            b->safety = LID_NOT_ATTACHED;
            printf("Safety stop: lid not attached.\n");
        }
    } else {
        b->lidAttached = 1;
        printf("Lid attached.\n");

        // only clear a stop that the lid caused
        if (b->safety == LID_NOT_ATTACHED) {
            b->safety = SAFE;
            if (b->mode == MODE_SAFETY) {
                b->mode = MODE_READY;
            }
        }
    }
}

// ===================== FARUQ: settings and statistics =====================

// Button 3: sets the speed. Returns 1 if changed, 0 if not.
int setSpeed(Blender *b, int speed)
{
    if (b->mode != MODE_READY && b->mode != MODE_SPINNING) {
        printf("Speed can only be changed when Ready or Spinning.\n");
        return 0;
    }
    if (speed < MIN_SPEED || speed > MAX_SPEED) {
        printf("Speed must be 1-3.\n");
        return 0;
    }

    b->speed = speed;
    printf("Speed set to %d.\n", b->speed);
    return 1;
}

// Button 4: sets the timer. Returns 1 if set, 0 if not.
int setTimer(Blender *b, int seconds)
{
    if (b->mode != MODE_READY) {
        printf("The timer can only be set when Ready.\n");
        return 0;
    }
    if (seconds < MIN_TIMER || seconds > MAX_TIMER) {
        printf("Timer must be 1-120 seconds.\n");
        return 0;
    }

    b->remainingTime = seconds;
    printf("Timer set to %d s.\n", b->remainingTime);
    return 1;
}

// Button 9: prints every run and the statistics.
void showHistory(const UsageRecord hist[], int count, int powerWatt)
{
    int totalTime = 0;
    int i;
    double energy;

    printf("\n=== Usage History ===\n");

    if (count == 0) {
        printf("No usage history yet.\n");
    }

    for (i = 0; i < count; i++) {
        printf("Run %d: %s | Speed: %d | Duration: %d seconds\n",
               i + 1,
               MODE_NAMES[hist[i].mode],
               hist[i].speed,
               hist[i].duration);

        totalTime += hist[i].duration;
    }

    energy = (double)powerWatt * totalTime / 3600000.0;

    printf("\n=== Statistics ===\n");
    printf("Total uses: %d\n", count);
    printf("Total time: %d seconds\n", totalTime);
    printf("Energy consumption: %.6f kWh\n", energy);
}


// ===================== HILQIM: motor, safety, time, history =====================

// Returns 1 if it is safe to run the motor, 0 if not.
int checkSafety(Blender *b)
{
   
    if (b == NULL) {
        return 0;
    }

    // Lid Safety Parameter
    if (!b->lidAttached) {
        b->safety = LID_NOT_ATTACHED;
        printf("%s\n", SAFETY_NAMES[LID_NOT_ATTACHED]);
        return 0;
    }

    // On Cooldown Run Prevention
    if (b->cooldownLeft > 0) {
        b->safety = MOTOR_OVERHEAT;
        printf("%s (%d s cooldown left)\n",
               SAFETY_NAMES[MOTOR_OVERHEAT], b->cooldownLeft);
        return 0;
    }

    // Overheat Prevention
    if (b->continuousSeconds > OVERHEAT_LIMIT) {
        b->safety = MOTOR_OVERHEAT;
        printf("%s\n", SAFETY_NAMES[MOTOR_OVERHEAT]);
        return 0;
    }

    b->safety = SAFE;
    return 1;
}

// Button 5 (isPulse = 0) and button 6 (isPulse = 1). Returns 1 if started.
int startBlending(Blender *b, int isPulse)
{
    
    if (b == NULL) {
        return 0;
    }

    if (!checkSafety(b)) {
        return 0;
    }

    if (b->mode != MODE_READY) {
        printf("Cannot start while in %s mode.\n", MODE_NAMES[b->mode]);
        return 0;
    }

    if (isPulse) {
        b->mode = MODE_PULSE;
        b->speed = PULSE_SPEED;
        b->remainingTime = PULSE_TIME;
        b->continuousSeconds = 0;
        printf("Pulse started (speed %d for %d s).\n", b->speed, b->remainingTime);
        return 1;
    }

    if (b->remainingTime <= 0) {
        printf("Set timer before starting.\n");
        return 0;
    }

    b->mode = MODE_SPINNING;
    b->continuousSeconds = 0;
    printf("Blending started at speed %d for %d s.\n", b->speed, b->remainingTime);
    return 1; 

}

// Button 7 (also called by togglePower, toggleLid, tickOneSecond).
void stopBlender(Blender *b, UsageRecord hist[], int *count)
{
    
    if (b == NULL) {
        return;
    }

     if (b->mode != MODE_SPINNING && b->mode != MODE_PULSE) {
        printf("Nothing to stop.\n");
        return;
    }

    if (b->continuousSeconds > 0) {
        addHistory(hist, count, b->mode, b->speed, b->continuousSeconds);
    }
    printf("Blender stopped after %d s.\n", b->continuousSeconds);

    b->continuousSeconds = 0;
    b->remainingTime = 0;
    b->mode = MODE_READY;
    b->safety = SAFE;
}

// Button 8: moves the simulation one second forward.
void tickOneSecond(Blender *b, UsageRecord hist[], int *count)
{
    
    if (b == NULL) {
        return;
    }

    // Overheat cooldown countdown
     // (counts down in any mode, so switching off and on cannot skip it)
    if (b->cooldownLeft > 0) {
        b->cooldownLeft--;
        if (b->cooldownLeft == 0) {
            b->safety = SAFE;
            if (b->mode != MODE_SAFETY) {
                printf("Cooldown complete.\n");
            } else if (b->lidAttached) {
                b->mode = MODE_READY;
                printf("Cooldown complete. Blender is Ready.\n");
            } else {
                b->safety = LID_NOT_ATTACHED;
                printf("Cooldown complete, but lid is not attached.\n");
            }
        } else {
            printf("Cooling down... %d s remaining.\n", b->cooldownLeft);
        }
        return;
    }

    // Active spinning or pulse countdown
    if (b->mode == MODE_SPINNING || b->mode == MODE_PULSE) {
        if (!b->lidAttached) {
            checkSafety(b);
            stopBlender(b, hist, count);
            b->mode = MODE_SAFETY;
            b->safety = LID_NOT_ATTACHED;
            return;
        }

        b->continuousSeconds++;
        b->remainingTime--;

        // Overheat trigger if spinning more than 60 seconds nonstop
        if (b->continuousSeconds > OVERHEAT_LIMIT) {
            checkSafety(b);
            stopBlender(b, hist, count);
            b->mode = MODE_SAFETY;
            b->safety = MOTOR_OVERHEAT;
            b->cooldownLeft = COOLDOWN_TIME;
            return;
        }

        // Timer finish
        if (b->remainingTime <= 0) {
            printf("Timer finished.\n");
            stopBlender(b, hist, count);
            return;
        }

        printf("Running (%s, speed %d): %d s remaining.\n",
               MODE_NAMES[b->mode], b->speed, b->remainingTime);
        return;
    }

    printf("Nothing to tick in %s mode.\n", MODE_NAMES[b->mode]);
}

// Adds one record to the history. Returns 1 if added, 0 if the array is full.
int addHistory(UsageRecord hist[], int *count, Mode mode, int speed, int duration)
{
    if (hist == NULL || count == NULL || *count < 0 || duration <= 0) {
        return 0;
    }

    if (*count >= MAX_HISTORY) {
        printf("History is full (max %d records).\n", MAX_HISTORY);
        return 0;
    }

    hist[*count].mode = mode;
    hist[*count].speed = speed;
    hist[*count].duration = duration;
    (*count)++;

    return 1;
}