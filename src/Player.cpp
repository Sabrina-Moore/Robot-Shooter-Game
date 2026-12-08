// Player.cpp

#include "Player.h"	
#include "Arena.h"	
#include "globals.h"
#include <iostream>	
#include <string>	
#include <cstdlib>	
using namespace std;

Player::Player(Arena* ap, int r, int c)
{
    if (ap == nullptr)
    {
        cout << "***** The player must be in some Arena!" << endl;
        exit(1);
    }
    if (r < 1 || r > ap->rows() || c < 1 || c > ap->cols())
    {
        cout << "**** Player created with invalid coordinates (" << r
            << "," << c << ")!" << endl;
        exit(1);
    }
    m_arena = ap;
    m_row = r;
    m_col = c;
    m_age = 0;
    m_dead = false;
}

int Player::row() const
{
    return m_row; //Return what row the player is at.
}

int Player::col() const
{
    return m_col; //Return what column the player is at.
}

int Player::age() const
{
    return m_age; //Return the player's age.
}

string Player::takeComputerChosenTurn()
{
    //computer chooses action and returns "" using priority scheduling 

    // priority: 
    // 1. highest priority = move out of danger
    // 2. Second priority = shoot a robot
    // 3. Third priority = move towards a robot or stand


    //create priority list and act
    //-----------------------------------------------------------------
    //priority 1 MOVE - looking in each direction (up, down, left, right), are there any robots 1 to 2 steps away?
        //if yes, that is danger zone - move away //how?

    //variables filled with impossible numbers as placeholder
    int dangerDir = -1;
    int shootDir = -1;


    for (int dir = 0; dir < 4; dir++) //for each direction
    {
        int r = m_row; //temp variable to move in a direction to find a robot
        int c = m_col;

        for (int steps = 0; steps < 1; steps++) //will look at the next two steps in each direction
        {
            switch (dir)
            {
            case UP:
            {
                r--;
                break;
            }
            case DOWN:
            {
                r++;
                break;
            }
            case LEFT:
            {
                c--;
                break;
            }
            case RIGHT:
            {
                c++;
                break;
            }
            }

            if (m_arena->nRobotsAt(r, c) > 0)
            {
                dangerDir = dir;
                break;
            }

        }
    }

    if (dangerDir != -1) //if robot is in 2 steps of player
    {
        int moveDir;

        switch (dangerDir)
        {
        case UP: //if dangerDir is UP, then move the opposite
        {
            moveDir = DOWN;
            break;
        }
        case DOWN:
        {
            moveDir = UP;
            break;
        }
        case LEFT:
        {
            moveDir = RIGHT;
            break;
        }
        case RIGHT:
        {
            moveDir = LEFT;
            break;
        }
        }
        move(moveDir);
        return "Moved!";
    }

    //-------------------------------------------
    // priority 2 SHOOT - looking in each direction (up, down, left, right) are there any robots within 5 steps?
        //if yes, shoot in that direction

    int shootDist = 999; //impossible number for placeholder

    for (int dir = 0; dir < 4; dir++) //for each direction
    {
        int r = m_row;
        int c = m_col;

        for (int steps = 0; steps < 5; steps++) //will look at the next 5 steps in each direction
        {
            switch (dir)
            {
            case UP:
            {
                r--;
                break;
            }
            case DOWN:
            {
                r++;
                break;
            }
            case LEFT:
            {
                c--;
                break;
            }
            case RIGHT:
            {
                c++;
                break;
            }
            }

            if (m_arena->nRobotsAt(r, c) > 0)
            {
                if (steps < shootDist)
                {
                    shootDist = steps;
                    shootDir = dir;
                }
                break;
            }
        }
    }

    if (shootDir != -1) {
        if (shoot(shootDir))
            return "Shot and hit!";
        else
            return "Shot and missed!";
    }

    //-------------------------------------------------------------
    //priority 3 - MOVE TOWARD ROBOT OR STAND - 

    int moveDir = -1; //impossible number for placeholder
    int closestRobot = 999;

    for (int dir = 0; dir < 4; dir++) //for each direction
    {
        int r = m_row;
        int c = m_col;

        for (int steps = 0; steps < 5; steps++) //for finding nearest robot
        {
            switch (dir)
            {
            case UP: {
                r--;
                break;
            }
            case DOWN: {
                r++;
                break;
            }
            case LEFT: {
                c--;
                break;
            }
            case RIGHT: {
                c++;
                break;
            }
            }

            if (m_arena->nRobotsAt(r, c) > 0)
            {
                if (steps < closestRobot)
                {
                    closestRobot = steps;
                    moveDir = dir;
                }
                break;
            }
        }
    }

    if (moveDir != -1) {
        move(moveDir);
        return "Moved!";
    }
    else {
        stand();
        return "Stood";
    }
}

//-------------------------------------------------------------------

void Player::stand()
{
    m_age++;
}

void Player::move(int dir)
{
    m_age++;
    switch (dir)
    {
    case UP:
        if (m_row > 1) //if row 0, that's out of the bounds
            m_row--;
        break;
    case DOWN:
        if (m_row < m_arena->rows())
            m_row++;
        break;
    case LEFT:
        if (m_col > 1)
            m_col--;
        break;
    case RIGHT:
        if (m_col < m_arena->cols())
            m_col++;
        break;
    }
}

bool Player::shoot(int dir)
{
    m_age++;

    if (rand() % 3 == 0)  // miss with 1/3 probability
        return false;

    int r = m_row; //temporary location
    int c = m_col;

    for (int steps = 0; steps < 5; steps++) {
        switch (dir) //"moves" the bullet in that direction
        {
        case UP:
            r--;
            break;
        case DOWN:
            r++;
            break;
        case LEFT:
            c--;
            break;
        case RIGHT:
            c++;
            break;
        }
        //check if bounds
        if (r < 1 || r > MAXROWS || c < 1 || c > MAXCOLS)
            return false;

        //if robot is here
        if (m_arena->nRobotsAt(r, c) > 0) {
            m_arena->damageRobotAt(r, c); //Damage the nearest robot in direction dir
            //inside damageRobotAt, the return statement means that only one robot at the location will be hit
            return true; //true if a robot is hit and damaged
        }
    }
    return false; //false if not hit
}

bool Player::isDead() const
{
    return m_dead;  // Return whether the player is dead
}

void Player::setDead()
{
    m_dead = true;
}