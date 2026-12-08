# Robot Shooter Game

For my Introduction to Data Structures (CSCI 2) class at El Camino college, we were assigned a project that takes a template code and we have to build a working game that allows a player to shoot robots in an arena. 

The image below shows an 8x8 2D arena as an example. 

![Arena Screenshot](assets/arena.png)

The starter code was one main.cpp file that had half of the class member functions incomplete. 

**I had to finish the incorrect code blocks and separate the file into appropriate header (.h) and implementation (.cpp) files, correcting includes and definitions.** 


## Requirements 

**Game Mechanics**
 - There is an arena of `.`, representing empty space, populated by robots `R` who move around the arena on their turn. There is also a player `@` who can move or shoot on their turn. The game ends by either the player shooting all the robots, or the player dying when a robot occupies the same space as the player.

- The size of the arena and the number of robots is determined by the creation of a class object of `Game`. No player or robot can move out of the arena. 

- On their turn, the player can quit the game, let the computer take their turn for them, move up, move down, move left, or move right by one space. The player can shoot up to five spaces away and always targets the nearest robot in that direction. 

- Robots can occupy the same space as each other and that changes their icon from `R` to a number. A hit damages a robot, and a robot is destroyed after taking two hits. 

**Not Allowed To**
- Add `friend` implementations to classes
- Add global variables besides constants
- Add public data members

**Will Need To**
- Fix and complete code to make it functional with the intended game behavior
- Decide which declarations belong to which header files and how to include guards
- Decide which class functions belong to which implementation files and how to include `if not defined` guards


## Template Code

The starter code had four classes:
- **Game** - manages the game flow (turns) and the `Arena` space.
- **Arena** - represents the board and owns a Player and a collection of Robots.
- **Player** - stores the player’s position, state, and handles actions (movement and shooting).
- **Robot** - stores a robot’s position, state, and handles damage and movement.

The program overall used Object-Oriented-Programming (OOP)to create a 'has-a' relationship between these classes, and these objects are connected with pointers. It also has private and public methods to inspect and change states (encapsulation), copy constructors, and overloaded assignment operators. 


## Work

The first step was understanding the template code and completing the incomplete sections to allow the program to run, even with errors. Being able to test the code was vital before dividing the code into separate files. 

I break down the harder decisions I made when completing the code below. 

![Completed Game](assets/computerChosenTurn.png)

### Pointers

All classes in this program store objects that point to other classes, letting the objects access each other's information. For example, `Player` and `Robot` each have a pointer looking back to their arena to check arena information. There are so many pointers in this program that keeping them organized was quite difficult. 


### Class constructors and data members

Constructors in C++ (unlike Python) have always been tricky for me to write, but the constructors are important to ensuring that objects are created with the right blueprint, and are called repeatedly to create new objects. There is also one instance of the Rule of Three in this program, where `Arena` has a copy constructor, destructor and assignment operator. 


### File linking (headers and includes)

The program is split across headers (`.h`), declaring classes, and implementation files (`.cpp`) that define member functions. Each class implementation includes its own header and the other headers it needs. The `.cpp` files contain all the class functions. 

The .cpp files are compiled separately, then linked together to create the program. For example, `main.cpp` includes `Game.h` and creates and runs a `Game`. Each header file has include guards to prevent the same declarations from being processed more than once. 


### Switch cases and If/Else branching

All behavior and game states are set by either If/Else branching or switch cases. Switch cases handle user decisions, like selecting movement, but also with how the smart computer turn decides when to move or shoot for the player in `Player.cpp`.

If/Else branches are used to determine general shooting logic and robot movement. This logic is also used for how the arena is displayed and created in `Arena.cpp` and how the game is played in `Game.cpp`.


## Challenges

These are sections of code that were particularly difficult for me to logic through. 

### Player::takeComputerChosenTurn()

In this challenging class method from player.cpp, the player has the option to allow a "smart computer" to take the turn for them. This meant that there needed to be a decision making tree that prioritized the players survival and moved them if they were "in danger" before shooting robots.

I knew there needed to be a priority system, but actually "defining danger" and how to respond to that as a behavior with loops and switch cases was complex and I think I made the smart computer too dumb, for it rarely survives past 10 steps. Did I make it too passive and it's too reliant on moving to avoid danger? 

Pseudocode:
```sh
if (player is in “danger” by being adjacent to a robot)
    move(in direction away from nearest robot);
    return "Moved!";
else if (player is not in danger && a robot is in range (5 steps))
    shoot(in direction towards robot);
    return "shot and missed!" || "shot and hit!";
else
    stand();
    return "stood.";
```

The highest priority is to move out of danger, following by shooting a robot, and lastly moving towards a robot or standing still. The program looks one step away from it in all directions to see if there is a robot in its immediate vicinity. If there is a robot, it will move away from that robot. If there is a robot within 5 steps, it will shoot at that robot. 

Unfortunately, the size of the arena and number of robots can make the space around the player very dense with robots, and so there is almost always a robot within one step of the player. 


### Function takeComputerChosenTurn()

This function is usable, but doesn't perform as well as the example game version. In my code, the play dies rather quickly with the random robot movement being too difficult to win. 


### Turn History
While the Player's age (how many turns the player has survived) does properly increment, I never implemented a move history component that was a project requirement. 


### Includes
I also couldn’t remove the <cstdlib> and <ctime> #includes from main.cpp because of ‘srand’ and ‘time’, but I never figured out what changes would allow their removal. 


### Edge Case Failures
When testing the edge cases, my code compiled correctly for them (except for 8 and 9 which were
supposed to fail), but for #2 to 7, the output didn’t have any message, so I’m not sure if they actually passed the requirement.


### Destroying a Robot
Are robots always destroyed after two hits? The behavior appears to work when testing, but it also isn't initialized in the constructor. 


## Running this Program

Depending on your IDE, you may need to have an environment to run this C++ code.

**Visual Studio Code**


**Visual Studio**
