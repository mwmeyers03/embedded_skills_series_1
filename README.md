# MSP430FR6989 · Alternating LEDs from Timer_A

This fork supplies a worked solution to the [IEEE UCF Embedded Programming Skills Series exercise](https://github.com/IEEE-UCF/embedded_skills_series_1). IEEE UCF provided the starter, project configuration and workshop structure. [The inherited revision](https://github.com/IEEE-UCF/embedded_skills_series_1/tree/397c731) is the place to start for the original fill-in exercise. Changes in this fork include the completed firmware, clock-fault handling, build script and host tests. The TI linker command file retains its original terms.

## What to observe

After reset, the green LED on P9.7 starts on and the red LED on P1.0 starts off. The timer interrupt swaps them twice a second. The CPU sleeps in LPM3 between interrupts. Both LEDs lit continuously indicate a failed crystal start or an oscillator fault observed by the interrupt handler.

| Setting | Value | Effect |
| --- | --- | --- |
| ACLK | LFXT, nominal 32,768 Hz | Low-frequency timebase |
| ACLK and Timer_A divisors | 1 | 32,768 timer ticks per second |
| CCR0 | 16,383 | 16,384 ticks per swap |
| Interrupt interval | 500 ms nominal | Each LED repeats every second |

Up mode counts from zero through CCR0 inclusive. The swap rate is ACLK divided by (CCR0 + 1). Change `SWAPS_PER_SECOND` in `main.h` to try another exact integer divisor. At four swaps per second each LED repeats twice per second. The preprocessor rejects fractional tick counts.

## Build and check

Import `embedded_skills_series` as an existing CCS project. Clean and rebuild before debugging. Old Debug files inherited from the workshop may contain stale paths or different code. To build without the IDE on Windows, run from the repository root with TI MSP430 tools and support files installed.

```powershell
./build.ps1 -CCS C:/ti/ccs1260/ccs -Version 21.6.1.LTS
```

The script compiles and links into `build/`, retains the MPU configuration, and checks that the map assigns the CCR0 interrupt vector at 0xFFE8 to main.obj. It does not program the board.

The portable test executes the production startup and interrupt functions against register doubles. From the root, use either toolchain.

```sh
cc -std=c11 -Wall -Wextra -Wno-unknown-pragmas -Itests tests/host.c -o host
./host
```

```bat
cl /W3 /WX /wd4068 /Itests tests\host.c /Fehost.exe
host.exe
```

The test forces seven failed crystal polls followed by a successful eighth, verifies GPIO bit preservation and clock dividers, exercises 10,000 swaps, then injects runtime and persistent boot faults. A bounded 4,096-attempt retry limit prevents indefinite startup waits. It is a polling budget, independent of a calibrated wall-clock timeout. A stopped timebase may prevent further interrupts, so the runtime check cannot diagnose every failure.

## Lab verification plan

The TI build and host simulation check the code and vector placement. Physical timing, crystal startup and low-power current remain bench checks.

1. Verify debugger and board selection using the [LaunchPad guide](https://www.ti.com/lit/ug/slau627a/slau627a.pdf). Check that the intended 32.768 kHz crystal is populated.
2. Measure both LED outputs with a logic analyzer. Expect approximately 0.5 s between opposite transitions and 1 s between rising edges on either channel. Record the actual interval and instrument resolution.
3. Repeat with four swaps per second. Inspect the clock registers and compare the period with the calculation above. See the [MSP430FR family guide](https://www.ti.com/lit/ug/slau367p/slau367p.pdf) for Timer_A and CS register semantics.
4. Examine the interrupt path and note why it does not need a software polling loop. Port writes occur in sequence, so there is a short transient between them.
