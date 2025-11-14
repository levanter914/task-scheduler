//macros
#ifndef SCHEDULER_HPP
#define SCHEDULER_HPP

#include <bits/stdc++.h>
using namespace std;

class Task {
public:
    int id;
    int arrival;
    int duration;
    long long startTime = -1;
    long long finishTime = -1;

    Task(int i, int a, int d)
        : id(i), arrival(a), duration(d) {} //initialization list
};

//comparator
//based of first arrival then check duration
class TaskCmp {
public:
    bool operator()(Task* a, Task* b) const {
        if (a->arrival == b->arrival)
            return a->duration > b->duration;
        return a->arrival > b->arrival;
    }
};

class Machine {
public:
    int id;
    int capacity;
    int running;

    Machine(int _id, int _cap)
        : id(_id), capacity(_cap), running(0) {}
};

class Scheduler {
private:
    vector<Machine> machines;
    priority_queue<Task*, vector<Task*>, TaskCmp> taskQueue;

    mutex mtx;
    condition_variable cv;

    chrono::steady_clock::time_point programStart;

    long long nowSec();

    void executeTask(Task* task, int mid);
    void machineWorker(int mid);

public:
    Scheduler(const vector<int>& capacities);
    void addTask(Task* t);
    void start();
};

#endif
