#ifndef _Zombie_H
#define _Zombie_H

#include "GameSpecs.h"
#include "Organism.h"

class Zombie : public Organism
{
protected: // Me
    int starveCount; // steps since last meal (for ZOMBIE_STARVE)
    int breedCount;  // steps since last breed (for ZOMBIE_BREED)

public:
    Zombie();
    Zombie( City *city, int size );
    virtual ~Zombie();

    void turn(); //all things a zombie may do on their turn. i.e. an eat/move or a regular move, and if allowed a bite or convert back to human

    // Me ----
    // polymorphic type id
    char getType() const override { return ZOMBIE_CH; }

    // starvation accessors
    int getStarveCount() const { return starveCount; }
    void incStarveCount() { ++starveCount; }
    void resetStarveCount() { starveCount = 0; }

    // breeding accessors
    int getBreedCount() const { return breedCount; }
    void incBreedCount() { ++breedCount; }
    void resetBreedCount() { breedCount = 0; }

};

#endif

