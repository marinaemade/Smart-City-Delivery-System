#include <iostream>
#include <string>
#include "../../include/task_scheduling.h"

using namespace std;

int main(int argc, char* argv[])
{
    runTaskScheduling();

    if (argc > 1 && string(argv[1]) == "recovery")
    {
        cout << "\nRunning the module again:\n";

        runTaskScheduling();
    }

    return 0;
}