#include "Organism.h"
#include "GameSpecs.h"

// Default ctor: no city, size 0, not moved
Organism::Organism()
    : x(0), y(0), size(0), moved(false), city(nullptr)
{
}

// Param ctor: assign city and size, position left to be set by City
Organism::Organism(City *city, int size)
    : x(0), y(0), size(size), moved(false), city(city)
{
}

Organism::~Organism(){}

// Print an organism as its type character, or SPACE_CH if null
ostream& operator<<(ostream &output, Organism *organism)
{
    if (!organism) {
        output << SPACE_CH;
    } else {
        output << organism->getType();
    }
    return output;
}
