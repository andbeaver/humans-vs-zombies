// cpp
#include "Human.h"
#include "City.h"

#include <vector>
#include <cstdlib>
// Default constructor
Human::Human():surviveCount(0){}
// Parameterized constructor
Human::Human(City *city, int size): Organism(city, size), surviveCount(0){}
// Destructor
Human::~Human(){}
// Turn function defining human behavior each time step
void Human::turn()
{
    int ox = getX();
    int oy = getY();

    // collect empty neighbor coordinates (N, S, E, W)
    vector<pair<int,int>> empties;
    const int dx[4] = {0, 0, 1, -1};
    const int dy[4] = {1, -1, 0, 0};

    for (int i = 0; i < 4; ++i) {
        int nx = ox + dx[i];
        int ny = oy + dy[i];
        if (nx < 0 || nx >= GRIDSIZE || ny < 0 || ny >= GRIDSIZE) continue;
        // Allow buildings as valid destinations
        if (city->getOrganism(nx, ny) == nullptr && !city->isBuilding(nx, ny)) {
            empties.emplace_back(nx, ny);
        }
    }

    // MOVE (random N/S/E/W if possible)
    if (!empties.empty()) {
        auto choice = empties[rand() % empties.size()];
        int nx = choice.first;
        int ny = choice.second;

        // move parent to chosen empty cell
        city->setOrganism(nullptr, ox, oy); // clear old
        city->setOrganism(this, nx, ny);   // set new position
    }
    // else: stay in place

    // BREED ------
    // End of time-step: increment survival and attempt RECRUIT if threshold reached
    incSurviveCount();

    if (getSurviveCount() >= HUMAN_BREED) {
        // collect empties again around current position (non-diagonal)
        int cx = getX();
        int cy = getY();
        vector<pair<int,int>> recruitEmpties;
        for (int i = 0; i < 4; ++i) {
            int rx = cx + dx[i];
            int ry = cy + dy[i];
            if (rx < 0 || rx >= GRIDSIZE || ry < 0 || ry >= GRIDSIZE) continue;
            // Allow recruitment into building tiles
            if (city->getOrganism(rx, ry) == nullptr && !city->isBuilding(rx, ry)) {
                recruitEmpties.emplace_back(rx, ry);
            }
        }


        if (!recruitEmpties.empty()) {
            auto choice = recruitEmpties[rand() % recruitEmpties.size()];
            int rx = choice.first;
            int ry = choice.second;
            Human *child = new Human(city, 1);
            // set child properties and place in city
            child->setMoved(true);
            city->setOrganism(child, rx, ry);
            resetSurviveCount();
        } else {
            // unable to recruit this turn -> reset counter per spec
            resetSurviveCount();
        }
    }
}
