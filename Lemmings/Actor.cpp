#include "Actor.h"
#include "StudentWorld.h"

void IceMonster::doSomething()
{
    Coord current= this->getCoord();

    Coord next = (getDirection() == GraphObject::right) ? Coord(current.x + 1, current.y) : Coord(current.x - 1, current.y);
        
    
    Coord belowNext = (getDirection() == GraphObject::right) ? Coord(current.x + 1, current.y - 1) : Coord(current.x - 1, current.y - 1);
    
    std::vector<Actor*> actors = getWorld()->getActors();
    
    bool canMove = false;
    bool isFloor = false;
    
    for (Actor* actor : actors)
    {
        if (actor->getCoord() == next && !actor->isLiving() && !actor->canMove())
        {
            canMove = true;
        }
        
        if (actor->getCoord() == belowNext && !actor->canMove())
        {
            isFloor = true;
        }
    }
    
    if (canMove || !isFloor)
    {
        this->setDirection((this->getDirection() + 180) % 360);
    }
    else
    {
        moveForward();
    }
    
    
    //this->setDirection((this->getDirection() + 180) % 360);
}
