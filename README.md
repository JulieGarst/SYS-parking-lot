# Parking Lot Control System

A simulation of a parking lot with an entry gate and an exit gate, written in C++ with threads.
Group exercise in *Systems Programming* at Aarhus University.

Every car and every gate runs in its own thread. They coordinate through shared flags protected by
**mutexes** and wait for each other with **condition variables**.
