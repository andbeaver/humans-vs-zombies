//Example main.cpp
//This supposes that city->step() calls the move method of each organism in the city
//in a single pass causing each to perform all tasks that it can.
#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <chrono>
#include <thread>
#include "Organism.h"
#include "City.h"
#include "GameSpecs.h"

// "/c/School/C++/Assignment4/cmake-build-debug/Assignment4.exe"

using namespace std;

void ClearScreen()
{
    //cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
    cout << "\n\n\n";
}

int main() {
    City *city = new City();
    chrono:: milliseconds interval(INTERVAL);

    while (city->getGeneration() < ITERATIONS
           && city->countType(HUMAN_CH) > 0
           && city->countType(ZOMBIE_CH) > 0) {
        this_thread::sleep_for(interval); // Time iterations
        ClearScreen();
        city->step();
        city->reset(); // increments city's generation
        cout << *city; // prints city

        // Print stats each generation
        cout << "GENERATION " << city->getGeneration() << endl;
        cout << "HUMANS: " << city->countType(HUMAN_CH) << endl;
        cout << "ZOMBIES: " << city->countType(ZOMBIE_CH) << endl;

    }//end while
    // Me
    // Final outcome
    cout << "\nSimulation ended after " << city->getGeneration() << " generations.\n";
    cout << "Final HUMANS: " << city->countType(HUMAN_CH) << "\n";
    cout << "Final ZOMBIES: " << city->countType(ZOMBIE_CH) << "\n";

    delete city;
    return 0;
}//end main