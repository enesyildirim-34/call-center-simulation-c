# call-center-simulation-c
Event-driven call center simulation in C utilizing custom Queue (FIFO) and Stack (LIFO) structures.
# Call Center Simulation (C)

An event-driven simulation of a customer support center implemented in C, managing incoming calls, agent availability, and prioritized call transfers.

## How It Works
- **Queue (FIFO):** Stores incoming callers waiting when all representatives are busy.
- **Stack (LIFO):** Prioritizes customers requesting a transfer so they are routed to the next available agent before standard queued callers.
- **Agent Allocation:** Dynamically tracks representative availability in an array and assigns the lowest-indexed available representative.

## Build & Run
> Requires an input file named `input05.txt` in the working directory containing representative count, event count, and timestamped events (`time type parameter`).

```bash
gcc call_center_simulation.c -o call_center_simulation
./call_center_simulation
