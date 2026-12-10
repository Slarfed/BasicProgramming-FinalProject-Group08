# BasicProgramming-FinalProject-Group08

Final project for Basic Programming in C. The program simulates a blender through a text menu. You turn it on, set a speed and a timer, and blend. It stops by itself if the lid comes off or if the motor runs for more than 60 seconds without a break, and it keeps a history of every run with the total time and energy used.

## Group 08

| No | Name | NPM |
| --- | --- | --- |
| 1 | Arfa Ahnaf Wahyumoro | 2606778190 |
| 2 | Muhammad Faruq Ramadhan | 2606730190 |
| 3 | Hilqim Hammam | 2606778846 |
| 4 | Jana Yahya Zakarya Mohamed Elshafee | 2606818774 |

## Building and running

```
gcc -Wall -o blender_sim main.c
./blender_sim
```

In Command Prompt, run `blender_sim.exe` instead of `./blender_sim`. In Dev-C++ you can also open `main.c` and press F11.

## Buttons

| Key | Button | What it does |
| --- | --- | --- |
| 1 | Power | Turns the blender on or off. Turning it off saves a run that was in progress. |
| 2 | Lid | Puts the lid on or takes it off. Taking it off while blending stops the motor. |
| 3 | Speed | Sets the speed from 1 to 3. |
| 4 | Timer | Sets the timer from 1 to 120 seconds. |
| 5 | Start | Starts blending if the lid is on and a timer is set. |
| 6 | Pulse | Spins at speed 3 for 2 seconds. |
| 7 | Stop | Stops the motor and saves the run. |
| 8 | Run one second | Moves time forward by one second. |
| 9 | History | Shows every run, the number of uses, the total time and the energy in kWh. |
| 0 | Exit | Powers off and ends the program. |

## Who writes what

All the code is in `main.c`, split into one section per member.

| Section | Functions |
| --- | --- |
| Arfa | `main`, `displayStatus`, `readIntInRange` |
| Jana | `initBlender`, `togglePower`, `toggleLid` |
| Faruq | `setSpeed`, `setTimer`, `showHistory` |
| Hilqim | `checkSafety`, `startBlending`, `stopBlender`, `tickOneSecond`, `addHistory` |

## Test cases

| No | Starting state | Input | Expected result |
| --- | --- | --- | --- |
| 1 | Off, lid on | Power on, speed 2, timer 5, start, then run one second five times | Time counts down from 5 to 0 and the blender goes back to Ready. History has one run: Spinning, speed 2, 5 s. |
| 2 | Ready, lid off, timer 10 s | Start, put the lid on, start again | The first start is refused with "Lid not attached". The second one starts spinning. |
| 3 | Spinning at speed 3 for 5 s | Take the lid off, then put it back on | Safety stop with the lid message and the 5 s run saved, then back to Ready. |
| 4 | Ready, lid on, speed 3 | Timer 90, start, run one second 61 times, start, run one second 30 times | At 61 s the motor overheats and the run is saved. Starting again is refused until 30 s of cool-down have passed, then it's Ready. |
| 5 | Ready | Set speed with 7, then abc, then 2 | Two error messages, and the speed ends up at 2. |
| 6 | Fresh start, after test 1 and one pulse | Show history | 2 uses, 7 s in total, 0.000778 kWh. |

Tests 2, 3 and 4 cover the safety conditions.

## Demo video

https://youtu.be/f58vEJj3y4w