// main.cpp : This file contains the 'main' function. Program execution begins and ends there.


#include "Game.h"
#include <cstdlib>
#include <ctime>
using namespace std;

//should only include Game.h and namespace, but removing <cstdlib> and <ctime> created errors

int main()
{
    // Initialize the random number generator.  (You don't need to
    // understand how this works.)
    srand(static_cast<unsigned int>(time(0))); //this line doesn't work without the two includes

    // Create a game
    // Use this instead to create a mini-game:   Game g(3, 3, 2);
    Game g(8, 8, 20);

    // Play the game
    g.play();
}
