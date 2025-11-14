# Task Scheduler

In my old code the machine threads ran in parallel but couldnt run multiple tasks simulatenously. 1 machine-> 1 task at a time.

To correct my code I have created it as follows: it runs a supervisor thread and each task there is a task thread in that machine. in a machine if no of task threads alive(running)==capacity the machine cant take more threads. when a task thread finishes a free slot is created in that machine.

I have also used OOPs concepts and created classes of Task and Machine with their constructors

I used header guards to include my class declarations from a separate header file

## Compile
`g++ -std=c++17 main.cpp scheduler.cpp -pthread -o scheduler`