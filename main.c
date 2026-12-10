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
    // TODO: print the status line and the button menu (0-9)
}

// Keeps asking until the user types one whole number between min and max.
int readIntInRange(const char *prompt, int min, int max)
{
    // TODO: re-ask until the input is one number between min and max
    return min;     // placeholder
}

// ===================== JANA: starting values, power, lid =====================

// Sets every field to its starting value.
void initBlender(Blender *b)
{
    // TODO: set the starting values (OFF, SAFE, speed 1, lid on, timers 0)
}

// Button 1: turns the blender on or off.
void togglePower(Blender *b, UsageRecord hist[], int *count)
{
    // TODO: OFF -> READY, any other mode -> stop the run, then OFF
}

// Button 2: attaches or removes the lid.
void toggleLid(Blender *b, UsageRecord hist[], int *count)
{
    // TODO: flip the lid; lid removed while running -> stop + SAFETY,
    // lid back on -> READY and SAFE
}

// ===================== FARUQ: settings and statistics =====================

// Button 3: sets the speed. Returns 1 if changed, 0 if not.
int setSpeed(Blender *b, int speed)
{
    // TODO: only in READY or SPINNING, speed must be 1-3
    return 0;
}

// Button 4: sets the timer. Returns 1 if set, 0 if not.
int setTimer(Blender *b, int seconds)
{
    // TODO: only in READY, seconds must be 1-120
    return 0;
}

// Button 9: prints every run and the statistics.
void showHistory(const UsageRecord hist[], int count, int powerWatt)
{
    // TODO: print each run, then uses, total time and kWh
}

// ===================== HILQIM: motor, safety, time, history =====================

// Returns 1 if it is safe to run the motor, 0 if not.
int checkSafety(Blender *b)
{
    // TODO: return 0 if the lid is off or the motor is cooling, else 1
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
    // TODO: from READY only, if safe; pulse = speed 3 for 2 s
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
    // TODO: save the run with addHistory, then back to READY
    if (b == NULL) {
        return;
    }

    if (b->mode == MODE_SPINNING || b->mode == MODE_PULSE) {
        if (b->continuousSeconds > 0) {
            addHistory(hist, count, b->mode, b->speed, b->continuousSeconds);
        }
        printf("Blender stopped.\n");
    }

    b->continuousSeconds = 0;
    b->remainingTime = 0;
    b->mode = MODE_READY;
    b->safety = SAFE;
}

// Button 8: moves the simulation one second forward.
void tickOneSecond(Blender *b, UsageRecord hist[], int *count)
{
    // TODO: count down timer and cool-down; over 60 s nonstop -> overheat
    if (b == NULL) {
        return;
    }

    // Overheat cooldown countdown
    if (b->mode == MODE_SAFETY && b->cooldownLeft > 0) {
        b->cooldownLeft--;
        if (b->cooldownLeft == 0) {
            b->safety = SAFE;
            if (b->lidAttached) {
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
    // TODO: add the record if the array is not full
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