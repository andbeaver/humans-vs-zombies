#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "City.h"
#include "GameSpecs.h"
#include "Organism.h"
#include "Human.h"
#include "Zombie.h"

#include <cstdlib>
#include <ctime>

using namespace std;

// Constructor to clear grid, seed RNG, place initial humans and zombies, and place buildings
City::City()
    : generation(0)
{
    // initialize grid and buildings
    for (int x = 0; x < GRIDSIZE; ++x) {
        for (int y = 0; y < GRIDSIZE; ++y) {
            grid[x][y] = nullptr;
            buildings[x][y] = false;
        }
    }

    srand(static_cast<unsigned>(time(nullptr)));

    // Helper lambda to populate N creatures of given factory
    auto placeN = [&](int N, auto factory) {
        int placed = 0;
        int capacity = GRIDSIZE * GRIDSIZE;
        if (N > capacity) N = capacity;
        while (placed < N) {
            int rx = rand() % GRIDSIZE;
            int ry = rand() % GRIDSIZE;
            if (!grid[rx][ry]) {
                Organism *o = factory(this, 1);
                setOrganism(o, rx, ry);
                ++placed;
            }
        }
    };
    // initial populations per GameSpecs.h
    placeN(HUMAN_STARTCOUNT, [](City *c, int s) -> Organism* { return new Human(c, s); });
    placeN(ZOMBIE_STARTCOUNT, [](City *c, int s) -> Organism* { return new Zombie(c, s); });

    // place buildings on empty cells
    int placedB = 0;
    int capacity = GRIDSIZE * GRIDSIZE;
    int target = BUILDING_COUNT;
    if (target > capacity) target = capacity;
    while (placedB < target) {
        int rx = rand() % GRIDSIZE;
        int ry = rand() % GRIDSIZE;
        if (!grid[rx][ry] && !buildings[rx][ry]) {
            buildings[rx][ry] = true;
            ++placedB;
        }
    }
}

// Destructor: delete all organisms
City::~City()
{
    for (int x = 0; x < GRIDSIZE; ++x) {
        for (int y = 0; y < GRIDSIZE; ++y) {
            delete grid[x][y];
            grid[x][y] = nullptr;
        }
    }
}

// Safe accessor with bounds check
Organism* City::getOrganism(int x, int y)
{
    if (x < 0 || x >= GRIDSIZE || y < 0 || y >= GRIDSIZE) return nullptr;
    return grid[x][y];
}

// Place an organism at (x,y)
void City::setOrganism(Organism *organism, int x, int y)
{
    // If organism is non-null, update its position and clear moved flag
    if (x < 0 || x >= GRIDSIZE || y < 0 || y >= GRIDSIZE) return;
    grid[x][y] = organism;
    if (organism) {
        organism->setPosition(x, y);
        organism->setMoved(false);
    }
}

bool City::isBuilding(int x, int y) const {
    if (x < 0 || x >= GRIDSIZE || y < 0 || y >= GRIDSIZE) return false;
    return buildings[x][y];
}
void City::setBuilding(int x, int y, bool val) {
    if (x < 0 || x >= GRIDSIZE || y < 0 || y >= GRIDSIZE) return;
    buildings[x][y] = val;
}

// call turn() on each organism that hasn't moved yet, then mark it moved
// Late binding
void City::step()
{
    for (int y = 0; y < GRIDSIZE; ++y) {
        for (int x = 0; x < GRIDSIZE; ++x) {
            Organism *org = grid[x][y];
            if (org && !org->hasMoved()) {
                // mark as moved so it won't be invoked again during this pass
                org->setMoved(true);
                // call species-specific behavior
                org->turn();
            }
        }
    }
}

// Reset moved flags for next generation and advance generation counter
void City::reset()
{
    for (int x = 0; x < GRIDSIZE; ++x) {
        for (int y = 0; y < GRIDSIZE; ++y) {
            if (grid[x][y]) grid[x][y]->setMoved(false);
        }
    }
    ++generation;
}

// Count organisms of given type character
int City::countType(char type)
{
    int cnt = 0;
    for (int x = 0; x < GRIDSIZE; ++x)
        for (int y = 0; y < GRIDSIZE; ++y)
            if (grid[x][y] && grid[x][y]->getType() == type)
                ++cnt;
    return cnt;
}

// print rows of the grid with colors and building markers
ostream& operator<<(ostream &output, City &city)
{
    for (int y = 0; y < GRIDSIZE; ++y) {
        for (int x = 0; x < GRIDSIZE; ++x) {
            // choose color for this cell
            if (city.grid[x][y] == nullptr) {
                if (city.buildings[x][y]) {
                    city.col(BUILDING_COLOR);
                    output << BUILDING_CH << ' ';
                    city.col(7);
                    continue;
                } else {
                    city.col(DASH_COLOR);
                }
            } else if (city.grid[x][y]->getType() == HUMAN_CH) {
                city.col(HUMAN_COLOR);
            } else if (city.grid[x][y]->getType() == ZOMBIE_CH) {
                city.col(ZOMBIE_COLOR);
            } else {
                city.col(7);
            }
            // Use the Organism stream helper to print the cell's character
            output << city.grid[x][y] << ' ';
            city.col(7);
        }
        output << '\n';
    }
    return output;
}

// Windows console API on Windows
void City::col(int c)
{
#ifdef _WIN32
    static HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hConsole == INVALID_HANDLE_VALUE) return;
    SetConsoleTextAttribute(hConsole, static_cast<WORD>(c));
#else
    (void)c; // no-op on non-Windows platforms
#endif
}
