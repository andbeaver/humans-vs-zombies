#ifndef _Organism_H
#define _Organism_H

#include <iostream>

using namespace std;

class City;

class Organism
{
protected:
    int x;
    int y;
    int size;
    bool moved;
    City *city;

public:
    Organism();
    Organism( City *city, int size);
    virtual ~Organism();
    virtual void turn() = 0; // pure virtual and late binding

    // Polymorphic type identifier (e.g., return HUMAN_CH or ZOMBIE_CH)
    virtual char getType() const = 0; // Me  --- pure virtual

    // Accessors for position --- Me
    int getX() const { return x; }
    int getY() const { return y; }
    void setPosition(int nx, int ny) { x = nx; y = ny; }

    // Moved flag accessors (ensure one move per turn) --- Me
    bool hasMoved() const { return moved; }
    void setMoved(bool m) { moved = m; }

    // Access to owner city
    City* getCity() const { return city; } // Me

    friend ostream& operator<<( ostream &output, Organism *organism );
};

#endif

