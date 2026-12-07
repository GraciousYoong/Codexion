*This project has been created as part of the 42 curriculum by gyoong.*

# Codexion

## Description

Codexion is a concurrency simulation written in C with POSIX threads.
A number of coders sit around a circular table. Between every two
neighbours lies one USB dongle, so there are as many dongles as coders.
To **compile**, a coder needs both the dongle on their left and the one on
their right at the same time. After compiling, the coder releases both
dongles, then **debugs** and **refactors** before trying to compile again.

Every coder must start compiling again within `time_to_burnout` ms of the
start of their last compile (or of the simulation start). If not, they
**burn out** and the simulation stops. The simulation also stops when every
coder has compiled at least `number_of_compiles_required` times.

Extra rules compared with the classic dining philosophers:

- After a dongle is released, it stays unusable for `dongle_cooldown` ms.
- When several coders want the same dongle, the arbiter decides who gets it
  using the chosen scheduler:
  - `fifo`: first come, first served (by request order).
  - `edf`: Earliest Deadline First, where the coder closest to burning out
    gets the dongle first.

The goal of the project is to learn threads, mutexes and condition
variables, and to design a simulation with no deadlock, no starvation
(when timings allow it), no data races and precise burnout detection.

## Instructions

### Compile

```bash
make        # builds ./codexion
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean + all
```

Compiled with `cc -Wall -Wextra -Werror -pthread`.

### Run

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Meaning |
|---|---|
| `number_of_coders` | Number of coders and dongles (at least 1) |
| `time_to_burnout` | Max ms between the start of two compiles |
| `time_to_compile` | ms spent compiling (holding both dongles) |
| `time_to_debug` | ms spent debugging |
| `time_to_refactor` | ms spent refactoring |
| `number_of_compiles_required` | Stop when every coder compiled this many times |
| `dongle_cooldown` | ms a dongle stays unusable after release |
| `scheduler` | `fifo` or `edf` |

All numbers must be non-negative integers that fit in an `int`.
Invalid input prints an error and the program exits.

### Examples

```bash
./codexion 5 800 200 200 200 5 10 fifo   # nobody should burn out
./codexion 4 410 200 100 100 5 0 edf     # tight but feasible
./codexion 1 800 200 200 200 5 10 fifo   # one coder: burns out at 800
./codexion 4 300 200 200 200 5 10 fifo   # impossible timing: burnout
```

### Output format

```
timestamp_in_ms X has taken a dongle
timestamp_in_ms X is compiling
timestamp_in_ms X is debugging
timestamp_in_ms X is refactoring
timestamp_in_ms X burned out
```

Timestamps are in ms since the simulation started. Nothing is printed after
a `burned out` line.

## Blocking cases handled

### Deadlock (Coffman's conditions)

A deadlock needs four conditions at once: mutual exclusion, hold and wait,
no preemption and circular wait. The first three are part of the rules
(a dongle is used by one coder, a coder holds one dongle while waiting for
the second, and nobody can steal a dongle). So the program breaks
**circular wait**:

- Odd coders take their **left** dongle first, then the right one.
- Even coders take their **right** dongle first, then the left one.

Because neighbours reach for their shared dongle in a different order, a
full circle of "everyone holds one and waits for the next" cannot form.

### Starvation and fairness

Each dongle has its own waiting queue, implemented as a min-heap (priority
queue). A coder may take a dongle only when they are at the top of that
dongle's queue.

- `fifo`: priority is the request ticket (`request_seq`), taken from a
  shared counter, so the earliest request wins.
- `edf`: priority is `burnout_deadline = last_compile + time_to_burnout`,
  so the coder closest to burning out wins. Equal deadlines fall back to
  `request_seq`, so the result is always deterministic.

A coder who just compiled gets a later deadline and a newer ticket, so they
cannot keep grabbing the same dongle in front of a waiting neighbour.

### Dongle cooldown

On release, a dongle records `available_at = now + dongle_cooldown`.
A coder at the top of the queue whose dongle is free but still cooling down
sleeps with `pthread_cond_timedwait` until `available_at`, instead of busy
looping.

### Precise burnout detection

A separate monitor thread checks every coder about every 1 ms. A coder
burns out when `now - last_compile >= time_to_burnout`, so the message is
printed well within 10 ms of the real burnout time. `last_compile` is read
under the coder's own mutex.

### Single coder

With one coder, the left and right dongle are the same dongle. The coder
takes it once, logs it, can never get a second one, and waits until the
monitor reports the burnout.

### Clean stop (no thread left waiting)

When the simulation ends, the monitor sets the stop flag and then
broadcasts on every dongle's condition variable (`wake_all_coders`). Any
coder sleeping on a dongle wakes up, sees the stop flag, releases what it
holds and exits, so `pthread_join` never hangs.

### Log serialization

Every log line is printed while holding `print_lock`, so lines never mix.
The burnout line sets the stop flag while still holding `print_lock`, so no
other coder can print after it.

## Thread synchronization mechanisms

### Primitives used

| Primitive | Where | Protects |
|---|---|---|
| `pthread_mutex_t dongle_lock` | one per dongle | `in_use`, `available_at`, the dongle's waiting heap |
| `pthread_cond_t dongle_cond` | one per dongle | waiting for the dongle to become free or for your turn |
| `pthread_mutex_t coder_lock` | one per coder | `last_compile` and `compile_count` (shared with the monitor) |
| `pthread_mutex_t seq_lock` | global | the shared ticket counter `next_seq` |
| `pthread_mutex_t print_lock` | global | stdout, so log lines never interleave |
| `pthread_mutex_t simulation_lock` | global | the `end_simulation` stop flag |

### How they work together

- **Taking a dongle:** the coder locks `dongle_lock`, pushes itself into the
  dongle's heap, then waits on `dongle_cond` until it is at the top of the
  heap, the dongle is not in use and the cooldown is over. Then it pops
  itself, marks the dongle in use and unlocks.
- **Releasing a dongle:** the coder locks `dongle_lock`, clears `in_use`,
  sets `available_at`, calls `pthread_cond_broadcast` while still holding
  the lock (so no wake-up is lost), and unlocks.
- **Coder ↔ monitor:** coders write `last_compile` and `compile_count`
  under `coder_lock`; the monitor reads them under the same lock. The
  monitor stops the simulation through `end_simulation` (under
  `simulation_lock`) and wakes sleepers with broadcasts. Coders check
  `is_stopped()` before each step and inside every wait loop.
- **Lock order:** a thread may take `simulation_lock` while holding
  `dongle_lock` or `print_lock`, but never takes another lock while holding
  `simulation_lock`. This fixed order prevents deadlocks between the
  internal locks.

### Race condition examples prevented

- Without `coder_lock`, the monitor could read `last_compile` while a coder
  is writing it, and report a wrong burnout.
- Without `seq_lock`, two coders could get the same ticket, and FIFO order
  would break.
- Without `simulation_lock`, a coder might read a half-updated stop flag and
  keep printing after a burnout.

### Sleeping precisely

`smart_sleep` sleeps in small steps (about 0.5 ms) and checks the real
clock (`gettimeofday`) and the stop flag each time, so long actions end on
time and stop quickly when the simulation ends.

## Resources

- `man pthread_create`, `man pthread_mutex_lock`, `man pthread_cond_wait`,
  `man pthread_cond_timedwait`, `man gettimeofday`
- Philosophers 42 guide (dining philosophers in C): https://medium.com/@ruinadd/philosophers-42-guide-the-dining-philosophers-problem-893a24bc0fe2
- Thread attributes (Oracle Multithreaded Programming Guide): https://docs.oracle.com/cd/E26502_01/html/E35303/attrib-27410.html#attrib-34610
- Heap in C (GeeksforGeeks): https://www.geeksforgeeks.org/c/heap-in-c/

### Use of AI

### AI Usage Disclaimer

AI was used as a learning assistant throughout this project. It helped explain technical concepts such as threads, mutexes, condition variables, data races, and deadlock conditions in simpler terms whenever I had further questions or difficulties understanding them.

I also used AI to brainstorm potential edge cases and improve the grammar, clarity, and readability of the project documentation.

All source code was written and edited by me. I also reviewed the implementation and made sure I understood every part of the code.
