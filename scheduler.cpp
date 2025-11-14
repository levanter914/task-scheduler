#include "scheduler.hpp"

//helper function to calculate time
long long Scheduler::nowSec() {
    return chrono::duration_cast<chrono::seconds>(
        chrono::steady_clock::now() - programStart
    ).count();
}

Scheduler::Scheduler(const vector<int>& capacities) {
    programStart = chrono::steady_clock::now();
    for (int i = 0; i < capacities.size(); i++)
        machines.emplace_back(i, capacities[i]);
}

//add task to the taskQueue
void Scheduler::addTask(Task* t) {
    taskQueue.push(t);
}

//task exec thread
void Scheduler::executeTask(Task* task, int mid) {
    this_thread::sleep_for(chrono::seconds(task->duration));

    lock_guard<mutex> lock(mtx);

    task->finishTime = nowSec();
    machines[mid].running--;

    long long waiting = task->startTime - task->arrival;

    cout << "[TASK FINISHED] ID=" << task->id
         << " Arrival=" << task->arrival
         << " Exec=" << task->duration
         << " Waiting=" << waiting
         << " Finished at=" << task->finishTime
         << " (by Machine " << mid << ")\n";

    cv.notify_all();
}

//machine thread
void Scheduler::machineWorker(int mid) {
    while (true) {
        Task* task;

        {
            unique_lock<mutex> lock(mtx);

            cv.wait(lock, [&] {
                return !taskQueue.empty() &&
                       machines[mid].running < machines[mid].capacity;
            });

            task = taskQueue.top();
            taskQueue.pop();

            long long cur = nowSec();
            if (cur < task->arrival) {
                lock.unlock();
                this_thread::sleep_for(chrono::seconds(task->arrival - cur));
                lock.lock();
            }

            machines[mid].running++;
            task->startTime = nowSec();

            cout << "[MACHINE " << mid << "] Started Task "
                 << task->id << " at t=" << task->startTime
                 << " (Arrival=" << task->arrival
                 << ", Exec=" << task->duration << ")\n";

            thread(&Scheduler::executeTask, this, task, mid).detach();
        }
    }
}

//starting the scheduler
void Scheduler::start() {
    vector<thread> threads;

    for (int i = 0; i < machines.size(); i++)
        threads.emplace_back(&Scheduler::machineWorker, this, i);

    for (auto& th : threads)
        th.join();
        
}
