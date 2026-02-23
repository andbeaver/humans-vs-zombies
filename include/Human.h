#ifndef _Human_H
#define _Human_H

#include "GameSpecs.h"
#include "Organism.h"

class Human : public Organism
{
protected: // Me
    int surviveCount; // steps survived since last recruit

public:
    Human();
    Human( City *city, int size);
    virtual ~Human();

    void turn(); //all things a human may do on their turn. i.e. a move, and if allowed a recruitment

    // Me ----
    // polymorphic type id
    char getType() const override { return HUMAN_CH; }

    // survive/breed counter accessors
    int getSurviveCount() const { return surviveCount; }
    void resetSurviveCount() { surviveCount = 0; }
    void incSurviveCount() { ++surviveCount; }
};

#endif

