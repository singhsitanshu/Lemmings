#include "StudentWorld.h"
#include "GameConstants.h"
#include <string>
#include <iostream>
using namespace std;

GameWorld* createStudentWorld(string assetPath)
{
    return new StudentWorld(assetPath);
}

// Students:  Add code to this file, StudentWorld.h, Actor.h, and Actor.cpp
// Do not change or remove the createStudentWorld implementation above.

StudentWorld::StudentWorld(string assetPath)
: GameWorld(assetPath)
{
}

int StudentWorld::init()
{
    Level lvl(assetPath());
    
    Level::LoadResult result = lvl.Level::loadLevel("level0" + to_string(getLevel()) + ".txt");
    
    if (result != Level::load_success)
    {
        cout << lvl.getErrorMessage() << endl;
        return GWSTATUS_LEVEL_ERROR;
    }
    
    for (int i = 0; i < VIEW_WIDTH; i++)
    {
        for (int j = 0; j < VIEW_HEIGHT; j++)
        {
            Level::MazeEntry h = lvl.getContentsOf(Coord(i, j));
            
            switch(h){
                case Level::empty:
                    break;
                case Level::floor:
                    actors_.push_back(new FloorBrick(Coord(i, j), this));
                    break;
                case Level::ice_monster:
                    actors_.push_back(new IceMonster(Coord(i, j), this));
                    break;
            }
        }
    }
        
    return GWSTATUS_CONTINUE_GAME;
}

int StudentWorld::move()
{
    // This code is here merely to allow the game to build, run, and terminate after you type q
    for (Actor* actor: actors_)
    {
        actor->doSomething();
    }
    
    setGameStatText("Game will end when you type q");
    
    return GWSTATUS_CONTINUE_GAME;
}

void StudentWorld::cleanUp()
{
    for (Actor* actor : actors_)
    {
        delete actor;
    }
    
    actors_.clear();
}

StudentWorld::~StudentWorld()
{
    cleanUp();
}
