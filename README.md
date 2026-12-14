*This project has been created as part of the 42 curriculum by ny-araza.*

# Codexion

> Master the race for resources before the deadline masters you.

## Description

**Codexion** is a multithreaded C simulation.

`number_of_coders` coders sit in a circle. Between each pair of neighbours lies one USB **dongle**, so there are as many dongles as coders. To **compile**, a coder needs **both** of their dongles (left and right). The life cycle of every coder is:

```
request dongles -> compile -> release dongles -> debug -> refactor -> (repeat)
```

Each coder must start compiling again before `time_to_burnout` ms have elapsed since the start of their last compile. Otherwise they **burn out** and the simulation stops immediately. The simulation also stops successfully when every coder has compiled at least `number_of_compiles_required` times.

After a dongle is released, it enters a **cooldown** of `dongle_cooldown` ms during which nobody can take it.

When several coders compete for the same dongles, a **scheduler** decides who goes first:

- `fifo`: the coder who has been waiting the longest goes first (First In, First Out).
- `edf`: the coder whose burnout deadline is the closest goes first (Earliest Deadline First).

The goals of the project are to learn POSIX threads, to prevent **deadlocks** and **starvation**, to detect burnout precisely, and to produce a **serialized, readable log**.

### Log format

```
<timestamp_ms> <coder_id> <action>
```

Actions: `has taken a dongle`, `is compiling`, `is debugging`, `is refactoring`, `burnout`.

## Instructions

### Compilation

```bash
make        # build the ./codexion binary
make clean  # remove object files
make fclean # remove object files and the binary
make re     # rebuild from scratch
```

The project is compiled with `cc -Wall -Wextra -Werror -pthread`.

### Execution

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coders (and of dongles) |
| `time_to_burnout` | Max time (ms) between the start of two compiles before burnout |
| `time_to_compile` | Duration (ms) of a compile |
| `time_to_debug` | Duration (ms) of the debugging phase |
| `time_to_refactor` | Duration (ms) of the refactoring phase |
| `number_of_compiles_required` | Compiles each coder must do for the simulation to end |
| `dongle_cooldown` | Time (ms) a dongle stays unavailable after being released |
| `scheduler` | `fifo` or `edf` |

All numeric arguments must be non-negative integers. Any invalid argument prints an error and the usage, then exits.

### Examples

```bash
# 5 coders, EDF scheduling, everyone must compile 7 times
./codexion 5 800 200 200 200 7 50 edf

# Same setup with FIFO scheduling
./codexion 5 800 200 200 200 7 50 fifo

# A burnout is expected here (a single coder only has one dongle)
./codexion 1 800 200 200 200 3 50 fifo
```

### Source files

| File | Role |
|---|---|
| `main.c`, `main_utils.c` | Argument handling, setup, thread creation and joining |
| `parse.c`, `ft_atoi.c` | Strict argument parsing and validation |
| `init.c` | Initialization of coders, dongles and sync primitives |
| `process.c`, `process_utils.c` | Coder routine (compile / debug / refactor), logging, state helpers |
| `resource.c`, `ressource_utils.c` | Dongle request, priority ("is it my turn?"), cooldown, release |
| `heap.c`, `heap_utils.c` | Priority queue (binary heap) used by the schedulers |
| `monitor.c`, `monitor_utils.c` | Monitor thread: burnout detection |
| `free.c` | Stopping the simulation, joining threads, cleanup |
| `utils.c` | Time helpers |
| `codexion.h` | Structures and prototypes |

## Blocking cases handled

### Deadlock prevention (Coffman's conditions)

A deadlock requires all four Coffman conditions at once. The solution breaks the **hold and wait** condition, and also reduces circular wait to an impossible situation:

- **Hold and wait is broken.** A coder never takes one dongle and then waits for the other. In `ft_taken_dongle`, both dongles are tested with `ft_can_take_dongles` and taken **atomically** under `resource_mutex`. Either the coder gets both, or none.
- **Circular wait cannot happen**, as a consequence: since nobody holds a dongle while waiting, no cycle of "A holds what B wants, B holds what C wants..." can form.
- Mutual exclusion is inherent to the problem (a dongle is used by one coder at a time) and there is no preemption, but those two conditions alone cannot cause a deadlock when hold-and-wait is removed.

### Starvation prevention

Every coder that wants to compile is pushed into a **priority heap** (`ft_heap_push`) ordered by the chosen scheduler (`ft_has_higher_priority`):

- `fifo`: ordered by `request_time` (oldest request first).
- `edf`: ordered by `deadline = last_compile_start + time_to_burnout` (closest deadline first).
- Ties are broken by coder id, so the order is always total and deterministic.

Before taking its dongles, a coder calls `ft_is_my_turn`: it must give way if a **neighbour sharing a dongle** (`ft_share_dongle`) has a higher priority **and** could take its dongles right now. This prevents a fast coder from repeatedly overtaking a neighbour who has been waiting longer, or who is closer to burnout.

### Cooldown handling

Each dongle stores `available` and `available_at`. On release (`ft_release_dongles`), `available_at = now + dongle_cooldown`. A dongle can only be taken if it is `available` **and** `available_at <= now` (`ft_can_take_dongles`).

When the only thing missing is the cooldown, the coder does not busy-wait: `ft_cooldown_end` computes the wake-up time and `ft_wait_cooldown` sleeps with `pthread_cond_timedwait` until the cooldown expires (or until it is woken up by a broadcast).

### Precise burnout detection

A dedicated **monitor thread** (`ft_monitor`) is responsible for burnout detection:

- It computes the nearest deadline among all coders who have not finished (`ft_get_next_deadline`).
- Instead of polling, it sleeps with `pthread_cond_timedwait` exactly until that deadline, so detection is accurate to about a millisecond.
- It is woken up early through `state_cond` whenever the state changes.
- When `now >= last_compile_start + time_to_burnout` for a coder, it marks the burnout, sets `simulation_running = 0`, prints `burnout` and wakes up every waiting coder (`ft_handle_burnout`).

### Immediate stop after a burnout

Once `simulation_running` is 0, no thread may stay blocked:

- Coders waiting for dongles are woken by a broadcast on `resource_cond` and leave their wait loop because the loop condition is `sim->simulation_running`.
- Long phases (compile / debug / refactor) are slept in short steps that check `ft_is_running`, so a coder in the middle of a very long phase stops right after a burnout instead of waiting for the full duration.
- `ft_join_threads` can therefore join every coder and the monitor without hanging.

### Log serialization

All output goes through `ft_print_action`, protected by `print_mutex`. Messages from different threads are never interleaved. The function also checks `ft_is_running`, so **no message is printed after the simulation has stopped**; the `burnout` line is the last one displayed.

### Special case: a single coder

With one coder there is only one dongle, so the coder can never get two. It takes its single dongle and then waits; the monitor reports the burnout when `time_to_burnout` expires, which is the expected behaviour.

## Thread synchronization mechanisms

Three mutexes and two condition variables are used, each protecting a distinct set of data, which limits contention and avoids lock-ordering problems.

| Primitive | Protects | Used by |
|---|---|---|
| `resource_mutex` + `resource_cond` | Dongles (`available`, `available_at`) and the priority heap | Coders, monitor (wake-up) |
| `state_mutex` + `state_cond` | `simulation_running`, `finished_coders`, coder state (`last_compile_start`, `compile_count`, `is_compiling`) | Coders, monitor |
| `print_mutex` | `stdout` | Everyone who logs |

### Dongles: `resource_mutex` and `resource_cond`

`ft_request_dongles` locks `resource_mutex`, pushes the coder into the heap, then loops in `ft_taken_dongle_priority`:

```c
while (sim->simulation_running)
{
    if (ft_is_my_turn(coder, now, sim))
        if (ft_taken_dongle(coder, sim))   /* takes BOTH dongles atomically */
            return (1);
    pthread_cond_wait(&sim->resource_cond, &sim->resource_mutex);
}
```

`pthread_cond_wait` atomically releases the mutex and sleeps, so a coder consumes no CPU while waiting. When a coder finishes compiling, `ft_release_dongles` updates both dongles and calls `pthread_cond_broadcast(&resource_cond)` **inside** the critical section, so every waiting neighbour re-evaluates its situation. Because the condition is re-checked in a `while` loop, spurious wake-ups are harmless.

### Race conditions prevented

- **Check-then-act on dongles:** the test `ft_can_take_dongles` and the assignment `available = 0` happen in the same critical section (`ft_taken_dongle`), so two neighbours can never take the same dongle.
- **Heap corruption:** all `ft_heap_push` / `ft_heap_remove` calls are made while holding `resource_mutex`.
- **Shared flag `simulation_running`:** readers go through `ft_is_running`, which locks `state_mutex`; writers (`ft_mark_finished`, `ft_stop_simulation`, the monitor) also hold `state_mutex`.
- **Compile bookkeeping:** `last_compile_start`, `compile_count` and `is_compiling` are modified under `state_mutex` in `ft_compile`, so the monitor never reads a half-updated state.
- **Interleaved output:** `print_mutex` serializes every `printf`.

### Coder <-> monitor communication

- The **monitor** waits on `state_cond` with `pthread_cond_timedwait` until the nearest deadline. If no coder is still running a deadline (everyone has finished), it blocks on `pthread_cond_wait`.
- When all coders have finished their compiles, `ft_mark_finished` sets `simulation_running = 0` and broadcasts `state_cond`, which wakes the monitor so it can terminate cleanly.
- On burnout, the monitor does the reverse: it broadcasts `state_cond` and then `resource_cond` (`ft_handle_burnout`, `ft_monitor_up_thread`), so coders blocked waiting for a dongle wake up and exit.
- Locks are never nested between `state_mutex` and `resource_mutex` in opposite orders: the monitor releases `state_mutex` before taking `resource_mutex`, which rules out a lock-ordering deadlock between them.

## Resources

### References

- POSIX Threads Programming (LLNL): https://hpc-tutorials.llnl.gov/posix/
- `man pthread_create`, `man pthread_mutex_lock`, `man pthread_cond_wait`, `man pthread_cond_timedwait`, `man gettimeofday`, `man usleep`
- Coffman conditions (deadlock): https://en.wikipedia.org/wiki/Deadlock_(computer_science)
- Earliest deadline first scheduling: https://en.wikipedia.org/wiki/Earliest_deadline_first_scheduling
- Binary heap: https://en.wikipedia.org/wiki/Binary_heap
- Operating Systems: Three Easy Pieces, chapters on concurrency: https://pages.cs.wisc.edu/~remzi/OSTEP/

### Use of AI

AI (Claude) was used as a support tool:

- **Debugging:** diagnosing why the program did not stop after a burnout (threads stuck in a long `usleep`) and the design of an interruptible sleep.
- **Code review:** spotting issues such as the repeated calls to `ft_monitor_check`, the `if (!status)` pointer test in `ft_create_thread_utils`, and a leftover debug `printf` in the parser.
