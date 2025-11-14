#include "scheduler.hpp"

int main() {
    /*vector<Task> tasks = {
        {1, 1, 2},
        {2,  1, 4},
        {3,  2, 1}
    };

    vector<int> serverCap = {1, 1};*/
    //-----------------------
    vector<Task> tasks = {
        {1, 1,8},
        {2, 1,12},
        {3, 3,13},
        {4,4,2},
        {5,6,6},
        {6,6,4},
        {7,8,1},
        {8,11,0}
    };

    vector<int> serverCap = {2,1,3};
    //------------------------
    /*vector<Task> tasks = {
        {1, 1,7},
        {2, 1,5},
    };

    vector<int> serverCap = {2,2};*/
    //------------------------
    //one server with overlapping arrival times
    /*vector<Task> tasks = {
        {1, 0, 4},
        {2, 1, 4},
        {3, 2, 3}
    };

    vector<int> serverCap = {2,1};*/
    //------------------------
    /*vector<Task> tasks = {
        {1, 8,8},
        {2, 8,12},
        {3, 8,13},
        {4, 8, 1}
    };

    vector<int> serverCap = {2,1};*/
    //------------------------
    //when there is only one server
    /*vector<Task> tasks = { 
        {0,0,2},
        {1,1,4},
        {2,10,2}
    };

    vector<int> serverCap = {1};*/

    //when there are multiple servers
    /*vector<Task> tasks = { 
        {0,0,2},
        {1,1,4},
        {2,8,2}
    };

    vector<int> serverCap = {1,1};*/

    Scheduler scheduler(serverCap);

    for (auto &t : tasks)
        scheduler.addTask(&t);

    scheduler.start();

    return 0;
}
