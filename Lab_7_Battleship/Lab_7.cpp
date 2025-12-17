/*************************************
Jack Ratcliffe
Computer Science Fall 2025
Due Date: 12/16/2025
Lab 7: Battleship Game
Description: A Battleship game where the user plays against the computer.
*************************************/

#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cstdlib> // For rand() and srand()
#include <ctime>   // For time()

using namespace std;

// Constants for the game
const int SIZE = 10;
const char WATER = '~';
const char SHIP = '#';
const char HIT = 'H';
const char MISS = 'M';

struct Coord { int x; int y; };

struct ship
{
    string name;
    int size;
    Coord cells[5]; // Tracks coordinates of the ship
    int numhits = 0;
};

struct Fleet
{
    ship ships[5] =
    {
        {"Carrier", 5},
        {"Battleship", 4},
        {"Cruiser", 3},
        {"Submarine", 3},
        {"Destroyer", 2}
    };
    int shipsRemaining = 5;
};

// Function Prototypes

void initializeGrid(char grid[SIZE][SIZE], char fillchar);
/*
Description: Fills a 10x10 grid with a specific character.
Pre: The grid is declared. 
Post: The entire grid is initialized with fillchar.
*/
void printBattleGrid(const char grid[SIZE][SIZE], bool isGuessGrid, string title);
/*
Description: Prints the grid with rows and column numbers.
Pre: Grid is populated. isGuessGrid determines if the ships are hidden.
Post: Grid is displayed. If isGuessGrid is true, ships (#) are shown as water (~).
*/

bool isValidPlacement(const char grid[SIZE][SIZE], Coord start, char direction, int shipSize);
/*
Description: Checks if a ship can be placed at a location without overlap or going out of bounds.
Pre: Grid exists, start coord, direction, and size.
Post: Returns true if placement is valid, otherwise false.
*/
void placeShip(char grid[SIZE][SIZE], Fleet& fleet, Coord start, char direction, int shipIndex);
/*
Description: Places a ship on the grid and updates the fleet struct.
Pre: Placement has been validated by isValidPlacement.
Post: Grid cells updated to SHIP (#), fleet coordinates updated.
*/

void setPlayerFleet(char playerGrid[SIZE][SIZE], Fleet& playerfleet);
/*
Description: Prompts user to place all 5 ships.
Pre: Player grid and fleet are initialized.
Post: User inputs valid coordinates and ships are placed on grid.
*/
void setComputerFleet(char computerGrid[SIZE][SIZE], Fleet& computerfleet);
/*
Description: Randomly places the computer's 5 ships.
Pre: Computer grid and fleet are initialized.
Post: Computer ships are placed in valid, non-overlapping locations.
*/

void displayMenu();
/*
Description: Displays the player's action menu.
Pre: None.
Post: Menu printed to console.
*/
void playerTurn(char playerGuessGrid[SIZE][SIZE], char computerGrid[SIZE][SIZE], char playerFleetGrid[SIZE][SIZE], Fleet& computerfleet);
/*
Description: Handles the player's turn (Menu, Firing, Viewing Grid).
Pre: Game loop is active.
Post: Player's action is executed, grids updated on Fire.
*/
void computerTurn(char computerGuessGrid[SIZE][SIZE], char playerGrid[SIZE][SIZE], Fleet& playerfleet);
/*
Description: Handles the computer's turn with Random firing.
Pre: Game loop is active.
Post: Computer picks random valid coordinate, fires, and updates grid.
*/

bool allShipsSunk(const Fleet& fleet);
int getShipIndexAtCoord(const Fleet& fleet, int x, int y);

int main()
{
    // Seed the random number generator
    srand(time(0));

    cout << "Battleship Game \n" << " Legend: '~' Water, '#' ship, 'H' Hit, 'M' Miss" << endl;
    cout << "---------------------------------------------" << endl;

    int wins = 0;
    int losses = 0;
    char playAgain = 'Y';

    // Main Game Loop
    while (playAgain == 'y' || playAgain == 'Y')
    {
        // 2 grids for the player (Fleet & Guesses) and 2 grides for the Computer
        char playerFleetGrid[SIZE][SIZE];
        char playerGuessGrid[SIZE][SIZE];
        char computerFleetGrid[SIZE][SIZE];
        char computerGuessGrid[SIZE][SIZE];

        // Initializes all grids to Water
        initializeGrid(playerFleetGrid, WATER);
        initializeGrid(playerGuessGrid, WATER);
        initializeGrid(computerFleetGrid, WATER);
        initializeGrid(computerGuessGrid, WATER);

        Fleet playerfleet;
        Fleet computerfleet;

        // Set up fleets
        cout << "Place your fleet:" << endl;
        setPlayerFleet(playerFleetGrid, playerfleet);

        cout << "Placing computer fleet..." << endl;
        setComputerFleet(computerFleetGrid, computerfleet);
        cout << "Computer fleet placed." << endl;

        // Turn Loop: Continue until one fleet is destroyed
        while (!allShipsSunk(playerfleet) && !allShipsSunk(computerfleet))
        {
            // Players turn
            playerTurn(playerGuessGrid, computerFleetGrid, playerFleetGrid, computerfleet);
            if (allShipsSunk(computerfleet)) break;

            // Computers turn
            computerTurn(computerGuessGrid, playerFleetGrid, playerfleet);
            if (allShipsSunk(playerfleet)) break;
        }

        // Determine Winner
        if (allShipsSunk(computerfleet))
        {
            cout << "Congratulations! You win!" << endl;
            wins++;
        }
        else if (allShipsSunk(playerfleet))
        {
            cout << "Sorry, you lose. Computer wins." << endl;
            losses++;
        }

        cout << "Score: Wins: " << wins << " Losses: " << losses << endl;
        cout << "Do you want to play again? (Y/N): ";
        cin >> playAgain;
    }
    return 0;
}

// Function Definitions

void initializeGrid(char grid[SIZE][SIZE], char fillchar)
{
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = fillchar;
        }
    }
}

void printBattleGrid(const char grid[SIZE][SIZE], bool isGuessGrid, string title)
{
    cout << "\n" << title << endl;
    cout << "  ";
    for (int j = 0; j < SIZE; j++)
    {
        cout << setw(2) << j + 1 << " "; // Print column headers
    }
    cout << endl;

    for (int i = 0; i < SIZE; i++) {
        cout << setw(2) << i + 1 << " "; // Print row headers
        for (int j = 0; j < SIZE; j++)
        {
            char displayChar = grid[i][j];
            // Hide ships if showing the guess grid
            if (isGuessGrid && displayChar == SHIP)
            {
                displayChar = WATER;
            }
            cout << " " << displayChar << " ";
        }
        cout << endl;
    }
    cout << "-----------------------------------------" << endl;
}

bool isValidPlacement(const char grid[SIZE][SIZE], Coord position, char direction, int shipSize)
{
    int x = position.x - 1; // Adjust for 0-based index
    int y = position.y - 1;

    for (int i = 0; i < shipSize; i++)
    {
        int checkX, checkY;

        if (direction == 'H' || direction == 'h')
        {
            checkX = x + i;
            checkY = y;
        }
        else // Vertical
        {
            checkX = x;
            checkY = y + i;
        }

        // Check boundaries
        if (checkX < 0 || checkX >= SIZE || checkY < 0 || checkY >= SIZE)
        {
            return false;
        }

        // Check for overlap with other ships
        if (grid[checkY][checkX] != WATER)
        {
            return false;
        }
    }
    return true;
}

void placeShip(char grid[SIZE][SIZE], Fleet& fleet, Coord position, char direction, int shipIndex)
{
    int x = position.x - 1;
    int y = position.y - 1;
    int shipSize = fleet.ships[shipIndex].size;

    for (int i = 0; i < shipSize; i++)
    {
        int placeX, placeY;

        if (direction == 'H' || direction == 'h')
        {
            placeX = x + i;
            placeY = y;
        }
        else // Vertical
        {
            placeX = x;
            placeY = y + i;
        }

        grid[placeY][placeX] = SHIP;
        fleet.ships[shipIndex].cells[i] = { placeX, placeY };
    }
}

void setPlayerFleet(char playerGrid[SIZE][SIZE], Fleet& playerfleet)
{
    for (int i = 0; i < 5; i++)
    {
        printBattleGrid(playerGrid, false, "Your Fleet Placement:");
        cout << "Placing " << playerfleet.ships[i].name << " (size " << playerfleet.ships[i].size << ")" << endl;
        Coord position;
        char direction = '\0';
        string input;

        while (true)
        {
            cout << "Enter starting coordinates (x y): ";
            if (!(cin >> position.x >> position.y))
            {
                cout << "Invalid input. Please enter numbers." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            cout << "Enter direction. (H for Horizontal, V for Vertical): ";
            while (true)
            {
                if (!(cin >> input))
                {
                    cout << "Invalid input. Please enter H or V: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    continue;
                }

                // Ensure single character in input
                if (input.length() != 1)
                {
                    cout << "Invalid input. Please enter only one character: ";
                    continue;
                }

                direction = input[0];

                // Check if input is valid
                if (direction == 'H' || direction == 'h' || direction == 'V' || direction == 'v')
                {
                    break;
                }
                cout << "Invalid direction. Please enter H or V: ";
            }

            // Attempt to place ship
            if (isValidPlacement(playerGrid, position, direction, playerfleet.ships[i].size))
            {
                placeShip(playerGrid, playerfleet, position, direction, i);
                break;
            }
            else
            {
                cout << "Invalid placement. Try again." << endl;
            }
        }
    }
}

void setComputerFleet(char computerGrid[SIZE][SIZE], Fleet& computerfleet)
{
    for (int i = 0; i < 5; i++)
    {
        Coord position;
        char direction;

        // Keep trying random positions until a valid position is found
        while (true)
        {
            position.x = rand() % SIZE + 1;
            position.y = rand() % SIZE + 1;

            if (rand() % 2 == 0)
            {
                direction = 'H';
            }
            else
            {
                direction = 'V';
            }

            if (isValidPlacement(computerGrid, position, direction, computerfleet.ships[i].size))
            {
                placeShip(computerGrid, computerfleet, position, direction, i);
                break;
            }
        }
    }
}

int getShipIndexAtCoord(const Fleet& fleet, int x, int y)
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < fleet.ships[i].size; j++)
        {
            if (fleet.ships[i].cells[j].x == x && fleet.ships[i].cells[j].y == y)
            {
                return i;
            }
        }
    }
    return -1;
}

bool allShipsSunk(const Fleet& fleet)
{
    return fleet.shipsRemaining == 0;
}

void displayMenu()
{
    cout << " Your Turn" << endl;
    cout << "1. Fire\n" << endl;
    cout << "2. View your ship grid\n" << endl;
    cout << "3. Surrender \n" << endl;
    cout << " Enter your choice: ";
}

void playerTurn(char playerGuessGrid[SIZE][SIZE], char computerGrid[SIZE][SIZE], char playerFleetGrid[SIZE][SIZE], Fleet& computerfleet)
{
    int choice;
    bool turnOver = false;

    while (!turnOver)
    {
        displayMenu();
        if (!(cin >> choice))
        {
            cout << "Invalid input. Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        switch (choice)
        {
        case 1: // FIRE
        {
            cout << "------------------------------" << endl;
            printBattleGrid(playerGuessGrid, true, "Your Guess Grid:");
            int x, y;
            cout << "Enter coordinates to fire at (x y): ";

            if (!(cin >> x >> y))
            {
                cout << "Invalid input. Please enter numbers." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            x--; y--; // Convert to 0-based index

            // Validates boundaries
            if (x < 0 || x >= SIZE || y < 0 || y >= SIZE)
            {
                cout << "Invalid coordinates. Try again." << endl;
                break;
            }

            // Check if already fired here
            if (playerGuessGrid[y][x] == HIT || playerGuessGrid[y][x] == MISS)
            {
                cout << "You already fired at these coordinates. Try again." << endl;
                break;
            }

            // Checks if the shot hit or miss
            if (computerGrid[y][x] == SHIP)
            {
                cout << "Hit!\n" << endl;
                playerGuessGrid[y][x] = HIT;
                computerGrid[y][x] = HIT;

                // Updates the ship hit count
                int shipIndex = getShipIndexAtCoord(computerfleet, x, y);

                if (shipIndex != -1)
                {
                    computerfleet.ships[shipIndex].numhits++;

                    // Check if ship is sunk
                    if (computerfleet.ships[shipIndex].numhits == computerfleet.ships[shipIndex].size)
                    {
                        cout << "You sunk the computer's " << computerfleet.ships[shipIndex].name << "!" << endl;
                        computerfleet.shipsRemaining--;
                    }
                }
            }
            else
            {
                cout << "Miss." << endl;
                playerGuessGrid[y][x] = MISS;
                if (computerGrid[y][x] != SHIP)
                {
                    computerGrid[y][x] = MISS;
                }
            }
            turnOver = true;
            break;
        }
        case 2: // View Grid
            printBattleGrid(playerFleetGrid, false, "Your Fleet Status:");
            break;
        case 3: // Surrender
            cout << "You surrendered. Game over." << endl;
            exit(0);
        default:
            cout << "Invalid choice. Try again." << endl;
        }
    }
}

void computerTurn(char computerGuessGrid[SIZE][SIZE], char playerGrid[SIZE][SIZE], Fleet& playerfleet)
{
    cout << "--------------------------" << endl;
    cout << "Computer's Turn:" << endl;
    int x, y;
    bool validShot = false;

    // Computer randomly selects a coordinate that hasn't been fired upon.
    while (!validShot)
    {
        x = rand() % SIZE;
        y = rand() % SIZE;

        if (playerGrid[y][x] == WATER || playerGrid[y][x] == SHIP)
        {
            validShot = true;
        }
    }

    int displayX = x + 1;
    int displayY = y + 1;
    cout << "Computer fires at (" << displayX << ", " << displayY << "): ";

    if (playerGrid[y][x] == SHIP)
    {
        cout << "Hit!" << endl;
        computerGuessGrid[y][x] = HIT;
        playerGrid[y][x] = HIT;

        int shipIndex = getShipIndexAtCoord(playerfleet, x, y);

        if (shipIndex != -1)
        {
            playerfleet.ships[shipIndex].numhits++;

            if (playerfleet.ships[shipIndex].numhits == playerfleet.ships[shipIndex].size)
            {
                cout << "The computer sunk your " << playerfleet.ships[shipIndex].name << "!" << endl;
                playerfleet.shipsRemaining--;
            }
        }
    }
    else
    {
        cout << "Miss." << endl;
        playerGrid[y][x] = MISS;
        computerGuessGrid[y][x] = MISS;
    }

    printBattleGrid(playerGrid, false, "Your Fleet Grid:");
}