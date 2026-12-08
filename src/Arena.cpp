// Arena.cpp

#include "Arena.h"	
#include "Player.h"	
#include "Robot.h"	
#include "globals.h"	
#include <iostream>	
#include <cstdlib>	
#include <string>	
using namespace std;

void clearScreen();

Arena::Arena(int nRows, int nCols)
{
    if (nRows <= 0 || nCols <= 0 || nRows > MAXROWS || nCols > MAXCOLS)
    {
        cout << "***** Arena created with invalid size " << nRows << " by "
            << nCols << "!" << endl;
        exit(1);
    }
    m_rows = nRows;
    m_cols = nCols;
    m_player = nullptr;
    m_nRobots = 0; 

    for (int i = 0; i < MAXROBOTS; i++)
        m_robots[i] = nullptr;
}

//-----------------------------------------------------
//RULE OF THREE
Arena::~Arena() //destructor
{
    delete m_player; //Delete the player

    for (int i = 0; i < m_nRobots; i++)
        delete m_robots[i]; //delete each robot element in the array 
}

Arena::Arena(const Arena& other) //copy constructor
{
    m_rows = other.m_rows;
    m_cols = other.m_cols;
    m_nRobots = other.m_nRobots;

    //copy the player's values and allocate a new player
    if (other.m_player != nullptr)
        m_player = new Player(*other.m_player);
    else
        m_player = nullptr;

    //copy the robot's values and allocate a new robot
    for (int i = 0; i < m_nRobots; i++)
    {
        if (other.m_robots[i] != nullptr)
            m_robots[i] = new Robot(*other.m_robots[i]);
        else
            m_robots[i] = nullptr;
    }
}

Arena& Arena:: operator=(const Arena& other) //assignment operator overload
{
    if (&other != this) { //check for self-copying using the pointer
        delete m_player;
        for (int i = 0; i < m_nRobots; i++) {
            delete m_robots[i];
        }

        //copy constructor info
        m_rows = other.m_rows;
        m_cols = other.m_cols;
        m_nRobots = other.m_nRobots;

        if (other.m_player != nullptr)
            m_player = new Player(*other.m_player);
        else
            m_player = nullptr;

        for (int i = 0; i < m_nRobots; i++)
        {
            if (other.m_robots[i] != nullptr)
                m_robots[i] = new Robot(*other.m_robots[i]);
            else
                m_robots[i] = nullptr;
        }
    }
    return *this;
}

//-----------------------------------------------------

int Arena::rows() const
{
    return m_rows; //Return the number of rows in the arena.
}

int Arena::cols() const
{
    return m_cols; //Return the number of columns in the arena.
}

Player* Arena::player() const
{
    return m_player;
}

int Arena::robotCount() const
{
    return m_nRobots;
}

int Arena::nRobotsAt(int r, int c) const
{
    // logic: need to check every(r, c) for robots - loop
    int count = 0;
    for (int i = 0; i < m_nRobots; i++)
    {
        if (m_robots[i]->row() == r && m_robots[i]->col() == c) { //Return the number of robots at row r, column c
            count++;
        }
    }
    return count;
}

void Arena::display(string msg) const
{
    // Position (row,col) in the arena coordinate system is represented in
    // the array element grid[row-1][col-1]
    char grid[MAXROWS][MAXCOLS]; //not initialized
    int r, c;

    // Fill the grid with dots
    for (r = 0; r < rows(); r++)
        for (c = 0; c < cols(); c++)
            grid[r][c] = '.';

    //Indicate each robot's position
     // If one robot is at some grid point, set the char to 'R'.
     // If it's 2 though 8, set it to '2' through '8'.  For 9 or more, set it to '9'.

       //loop to check each location
    for (r = 1; r <= rows(); r++)
    {
        for (c = 1; c <= cols(); c++) {

            if (nRobotsAt(r, c) == 1) {
                grid[r - 1][c - 1] = 'R'; //grid[r-1][c-1] because the grid boundary and nRobotsAt 
                //both use coordinates (1,1) but array indices are (0,0)
            }
            else if (nRobotsAt(r, c) >= 2 && nRobotsAt(r, c) <= 8) {
                grid[r - 1][c - 1] = '0' + nRobotsAt(r, c);
            }
            else if (nRobotsAt(r, c) >= 9) {
                grid[r - 1][c - 1] = '9';
            }
        }
    }

    // Indicate player's position
    if (m_player != nullptr)
    {
        // Set the char to '@', unless there's also a robot there,
        // in which case set it to '*'.
        char& gridChar = grid[m_player->row() - 1][m_player->col() - 1];
        if (gridChar == '.')
            gridChar = '@';
        else
            gridChar = '*';
    }

    // Draw the grid
    clearScreen();
    for (r = 0; r < rows(); r++)
    {
        for (c = 0; c < cols(); c++)
            cout << grid[r][c];
        cout << endl;
    }
    cout << endl;

    // Write message, robot, and player info
    cout << endl;
    if (msg != "")
        cout << msg << endl;
    cout << "There are " << robotCount() << " robots remaining." << endl;
    if (m_player == nullptr)
        cout << "There is no player." << endl;
    else
    {
        if (m_player->age() > 0)
            cout << "The player has lasted " << m_player->age() << " steps." << endl;
        if (m_player->isDead())
            cout << "The player is dead." << endl;
    }
}

bool Arena::addRobot(int r, int c)
{
    // If MAXROBOTS have already been added, return false.  Otherwise,
    // dynamically allocate a new robot at coordinates (r,c).  Save the
    // pointer to the newly allocated robot and return true.

    if (m_nRobots >= MAXROBOTS)
        return false;

    m_robots[m_nRobots] = new Robot(this, r, c);
    m_nRobots++;
    return true;
}

bool Arena::addPlayer(int r, int c)
{
    // Don't add a player if one already exists
    if (m_player != nullptr)
        return false;

    // Dynamically allocate a new Player and add it to the arena
    m_player = new Player(this, r, c);
    return true;
}

void Arena::damageRobotAt(int r, int c)
{
    // Damage only robot at row r, column c if at least one is there.
    // If the robot does not survive the damage, destroy it.
    for (int i = 0; i < m_nRobots; i++)
    {
        if (m_robots[i]->row() == r && m_robots[i]->col() == c)
        {
            if (!m_robots[i]->takeDamageAndLive()) //(false = survived, true = died)
            {
                delete m_robots[i];
                m_robots[i] = m_robots[m_nRobots - 1];
                m_robots[m_nRobots - 1] = nullptr;
                m_nRobots--;
            }
            return;
        }
    }
}

bool Arena::moveRobots()
{
    for (int k = 0; k < m_nRobots; k++)
    {
        // Have the k-th robot in the arena make one move.
        // If that move results in that robot being in the same position as the player, the player dies.

        m_robots[k]->move();

        if (m_player != nullptr && m_robots[k]->row() == m_player->row() && m_robots[k]->col() == m_player->col())
        {
            m_player->setDead();
        }
    }

    // return true if the player is still alive, false otherwise
    return !m_player->isDead();
}
