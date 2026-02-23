// cpp
#include "Zombie.h"
#include "City.h"
#include "Human.h"

#include <vector>
#include <cstdlib>
#include <new> // placement new

using namespace std;

Zombie::Zombie() : starveCount(0), breedCount(0){}

Zombie::Zombie(City *city, int size): Organism(city, size), starveCount(0), breedCount(0){}

Zombie::~Zombie(){}

// Method for zombie actions each turn
// Zombies can move, eat humans, breed (convert humans), and starve (convert back to humans)
void Zombie::turn() {
    int ox = getX();
    int oy = getY();

    // 8 directions: N, S, E, W, NE, NW, SE, SW
    const int dx[8] = {0, 0, 1, -1, 1, -1, 1, -1};
    const int dy[8] = {1, -1, 0, 0, 1, 1, -1, -1};

    vector<pair<int,int>> humanNeighbors;
    vector<pair<int,int>> emptyNeighbors;

    // collect neighbors (respect bounds)
    for (int i = 0; i < 8; ++i) {
        int nx = ox + dx[i];
        int ny = oy + dy[i];
        if (nx < 0 || nx >= GRIDSIZE || ny < 0 || ny >= GRIDSIZE) continue;
        Organism *o = city->getOrganism(nx, ny);
        // Zombies may not enter building tiles: treat building cells as blocked
        if (o == nullptr && !city->isBuilding(nx, ny)) {
            emptyNeighbors.emplace_back(nx, ny);
        } else if (o && o->getType() == HUMAN_CH) {
            humanNeighbors.emplace_back(nx, ny);
        }
    }

    bool ate = false;

    // MOVE / EAT: prefer humans (diagonals allowed)
    if (!humanNeighbors.empty()) {
        auto choice = humanNeighbors[rand() % humanNeighbors.size()];
        int nx = choice.first;
        int ny = choice.second;

        // ensure target is not a building
        if (!city->isBuilding(nx, ny)) {
            // remove the human
            delete city->getOrganism(nx, ny);
            city->setOrganism(nullptr, nx, ny);

            // move zombie from old cell to eaten cell
            city->setOrganism(nullptr, ox, oy);
            city->setOrganism(this, nx, ny);

            resetStarveCount();
            incBreedCount();
            ate = true;
        }
    }
    else if (!emptyNeighbors.empty()) {
        // move to random empty non-building cell
        auto choice = emptyNeighbors[rand() % emptyNeighbors.size()];
        int nx = choice.first;
        int ny = choice.second;

        city->setOrganism(nullptr, ox, oy);
        city->setOrganism(this, nx, ny);

        incStarveCount();
        incBreedCount();
    } else {
        // could not move or eat
        incStarveCount();
        incBreedCount();
    }

    // BREED: after move/eat attempt to convert a random adjacent human (including diagonal)
    if (getBreedCount() >= ZOMBIE_BREED) {
        int cx = getX();
        int cy = getY();
        vector<pair<int,int>> adjHumans;
        // Scan all 8 surrounding cells (N, S, E, W and 4 diagonals)
        for (int i = 0; i < 8; ++i) {
            int hx = cx + dx[i];
            int hy = cy + dy[i];
            if (hx < 0 || hx >= GRIDSIZE || hy < 0 || hy >= GRIDSIZE) continue;
            Organism *o = city->getOrganism(hx, hy);
            // Only convert humans that are not inside buildings (buildings block zombies)
            if (o && o->getType() == HUMAN_CH && !city->isBuilding(hx, hy)) {
                adjHumans.emplace_back(hx, hy);
            }
        }

        if (!adjHumans.empty()) {
            // pick one adjacent human at random to convert
            auto choice = adjHumans[rand() % adjHumans.size()];
            int hx = choice.first;
            int hy = choice.second;

            // remove human and place new Zombie there
            delete city->getOrganism(hx, hy);
            // create a new Zombie at that location (converted human -> zombie)
            Zombie *zptr = new Zombie(city, 1);
            // converted zombie should not act this generation
            zptr->setMoved(true);
            // place new zombie into the city grid
            city->setOrganism(zptr, hx, hy);

            resetBreedCount();
        }
        // if no human available, keep breedCount so next opportunity remains possible
    }

    // STARVATION: convert this zombie back to a human if it has starved enough
    if (getStarveCount() >= ZOMBIE_STARVE) {
        // capture current position before overwriting object
        City *c = city;
        int cx = getX();
        int cy = getY();

        // Create new Human object at this position
        Human *hptr = new Human(c, 1);
        c->setOrganism(hptr, cx, cy);
        hptr->setMoved(true); // converted human should not act this generation

        // delete this zombie object and return immediately
        delete this;
        return;
    }
}
