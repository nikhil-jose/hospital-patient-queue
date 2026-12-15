# Hospital Patient Queue System

A console program in C that manages patients waiting in a hospital. Patients with higher urgency are treated first, and if two patients have the same urgency, the one who came earlier goes first.

## Features
- Add a patient (id, name, age, urgency)
- Treat the next patient based on urgency and arrival order
- Show all waiting patients
- Records are saved to a file and loaded again when the program starts

## Urgency levels
1 = low, 2 = medium, 3 = high

## How to run
You need a C compiler like gcc.

```
gcc hospital_queue.c -o hospital_queue
./hospital_queue
```

On Windows, run `hospital_queue.exe` instead.

Choose option 4 to save and exit. The data is stored in `patients.txt`, which gets created automatically.

## Concepts used
Arrays of structures, loops, functions, file handling.
