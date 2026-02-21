#ifndef ACTOR_H_
#define ACTOR_H_

#include "GraphObject.h"

class StudentWorld;

// Students:  Add code to this file, Actor.cpp, StudentWorld.h, and StudentWorld.cpp
class Actor : public GraphObject
{
public:
    Actor(int imageID, Coord start, StudentWorld* world) : GraphObject(imageID, start)
    {
        world_ = world;
    }
    
    virtual ~Actor()
    {}
    
    virtual bool canMove() = 0;

    virtual void doSomething() = 0;
    
    virtual bool isLiving() = 0;
    
    virtual StudentWorld* getWorld() const
    {
        return world_;
    }

private:
    StudentWorld *world_;
};

class FloorBrick : public Actor
{
public:
    FloorBrick(Coord start, StudentWorld* world) : Actor(IID_FLOOR, start, world) {}
    virtual ~FloorBrick() {}
    
    virtual bool canMove()
    {
        return false;
    }
    
    virtual bool isLiving()
    {
        return false;
    }
    
    virtual void doSomething() {};
};

class IceMonster : public Actor
{
public:
    IceMonster(Coord start, StudentWorld* world) : Actor(IID_ICE_MONSTER, start, world) {}
    virtual ~IceMonster() {}
    
    virtual bool canMove()
    {
        return false;
    }
    
    virtual bool isLiving()
    {
        return true;
    }
    
    virtual void doSomething();
};

#endif // ACTOR_H_
