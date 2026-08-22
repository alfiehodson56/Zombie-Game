//Libraries used
#include <iostream>
#include <map>
#include <random>
#include <vector>
#include <array>
#include <cctype>

//Using
using namespace std;

//Enum of map tile types
//Assign each type a character
enum class MapTileType : char {
    START = 'S',
    END = 'E',
    ROAD = '.',
    PATH = '.', //Change to x for debugging
    WALL = '#',
    TRAP = ',',
    CHEST = 'C',
};

//Enum of resource types
//Assign each type a character
enum class ResourceType : char {
    AMMO = 'A',
    FOOD = 'F',
    KEY = 'K',
};

//Enum of character types
//Assign each type a character
enum class CharacterType : char {
    PLAYER = 'P',
    ZOMBIE = 'Z',
};

//Enum for states of the game
enum class GameState {
    PLAYING,
    WON,
    LOST
};

//Random number generator that takes min and max values and returns a random number between them
int randomNumber(int min, int max) {
    if (min == max) {
        return min;
    }
    while (true) {
        int result = rand() % (max - min + 1) + min;
        return result;
    }
}

//Function to allow the user to select a difficulty
int difficultyOption() {
    //Declare variables
    int option;

    //Display difficulty options
    cout << "--------------" << endl;
    cout << "| DIFFICULTY |" << endl;
    cout << "--------------" << endl;
    cout << "What difficulty would you like?" << endl;
    cout << "Easy = 1 / Medium = 2 / Hard = 3" << endl;
    cout << "Press 4 to exit" << endl;

    //Get input and validate
    while (true) {
        //Make sure that the input is an integer
        //If the input is not an integer then make the user try again
        if (!(cin >> option)) {
            cin.clear();
            cin.ignore();
            cout << "Invalid option!" << endl;
            cout << "Try again" << endl;
            continue;
        }
        //Make sure that the input is between the numbers 1 and 4
        //If not make the user try again
        if (option >= 1 && option <= 4) {
            break;
        }
        cout << "Invalid option!" << endl;
        cout << "Try again" << endl;
    }

    //Return the difficulty option selected
    switch (option) {
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        case 4:
            //If the user inputs 4 then end the program
            cout << "Exiting" << endl;
            exit(0);
            break;
        default:
            break;
    }
    return -1;
}

//Base Tile class
class Tile {
public:
    //Declare and initialize variables
    array<int, 2> position;
    char stringChar = '.';

    //Default constructor for Tile
    Tile() : position({0, 0}) {}

    //Constructor for Tile that takes row and column as parameters
    Tile(int row, int col) : position({row, col}) {}

    //Constructor for Tile that takes position as a parameter
    Tile(array<int, 2> pos) : position(pos) {}
};

//MapTile class that inherits from Tile
class MapTile : public Tile {
public:
    //Declare and initialize variables
    MapTileType tileChar = MapTileType::ROAD;
    bool isWalkable = true;

    //Constructor for MapTile that takes row and column as parameters
    MapTile(int row, int col) : Tile(row, col) {}

    //Constructor for MapTile that takes position as a parameter
    void setType(MapTileType t) {
        tileChar = t;
        isWalkable = t != MapTileType::WALL; //Set as walkable if it is not a wall
        stringChar = static_cast<char>(t); //Set stringChar as char of the tile type
    }

    //Get the tile type
    MapTileType getType() const {return tileChar; }

    //Check if the tile is either a road or a path
    bool isRoad() const {
        return tileChar == MapTileType::ROAD || tileChar == MapTileType::PATH;
    }
};

//Character class that inherits from Tile
class Character : public Tile {
protected:
    //Declare and initialize variables
    CharacterType type;
    vector<vector<MapTile>> gameMap;

    //Function to move the characters
    void moveCharacter(int x, int y) {
        //Check if the new character position is valid
        //If not then return
        if (gameMap.empty() || x < 0 || y < 0 || x >= gameMap.size() || y >= gameMap[0].size()) {return; }
        //Check if the new character position is walkable
        //If not then return
        if (!gameMap[x][y].isWalkable) {return; }
        //Update the characters position
        position = {x, y};
    }

    //Function to update the health of a character
    //Takes value as a parameter
    void updateHealth(int value) {
        //Add the value to health
        health = health + value;
        //Check if health is greater than 100
        //If so set health to 100
        if (health > 100) {
            health = 100;
            //Check if health is less than 0
            //If so set health to 0 and output that the character is dead
        } else if (health < 0) {
            health = 0;
            cout << stringChar << " is dead" << endl;
        }
    }

    //Function to update the ammo of a character
    //Takes value as a parameter
    void updateAmmo(int value) {
        //Add the value to ammo
        ammo = ammo + value;
        //Check if ammo is less than 0
        //If so set ammo to 0
        if (ammo < 0) {
            ammo = 0;
        }
    }

public:
    //Declare and initialize variables
    int movesLeft = 200;
    int health = 100;
    int ammo = 2;
    int points = 0;

    //Constructor for Character that takes position, gameMap and role as parameters
    Character(array<int, 2> position, vector<vector<MapTile>> gameMap_, CharacterType t) :
    Tile(position), gameMap(gameMap_), type(t) {
        //Set stringChar as char of the character type
        stringChar = static_cast<char>(t);
    }

    //Default constructor for Character
    Character() : Tile(0, 0) {
        //Default type is PLAYER
        type = CharacterType::PLAYER;
    };

    //Function to move the character up
    void moveUp() {
        //Call the moveCharacter function with the new position
        moveCharacter(position[0] - 1, position[1]);
        //Decrement movesLeft
        movesLeft = movesLeft - 1;
    }

    //Function to move the character down
    void moveDown() {
        //Call the moveCharacter function with the new position
        moveCharacter(position[0] + 1, position[1]);
        //Decrement movesLeft
        movesLeft = movesLeft - 1;;
    }

    //Function to move the character left
    void moveLeft() {
        //Call the moveCharacter function with the new position
        moveCharacter(position[0], position[1] - 1);
        //Decrement movesLeft
        movesLeft = movesLeft - 1;
    }

    //Function to move the character right
    void moveRight() {
        //Call the moveCharacter function with the new position
        moveCharacter(position[0], position[1] + 1);
        //Decrement movesLeft
        movesLeft = movesLeft - 1;
    }
};

//Player class that inherits from Character
class Player : public Character {
public:
    //Declare and initialize variables
    int keys = 0;

    //Default constructor for Player
    Player() : Character() {}

    //Constructor for Player that takes position and gameMap as parameters
    Player(array<int, 2> pos, vector<vector<MapTile> > gameMap_) :
    Character(pos, gameMap_, CharacterType::PLAYER) {};

    //Function to add points to the player
    void addPoints(int value) {
        points = points + value;
    }

    //Function to add 25 health and 100 points to the player
    void addHealth() {
        updateHealth(25);
        addPoints(100);
    }

    //Function to remove 25 health from the player
    void removeHealth() {
        updateHealth(-25);
    }

    //Function to add 1 ammo and 100 points to the player
    void addAmmo() {
        updateAmmo(1);
        addPoints(100);
    }

    //Function to remove 1 ammo and add 500 points to the player
    //Add 500 points as using ammo means that a zombie has been killed
    void removeAmmo() {
        updateAmmo(-1);
        addPoints(500);
    }

    //Function to add a key to the player
    void addKey() {
        keys = keys + 1;
    }

    //Function to remove a key from the player
    void removeKey() {
        keys = keys - 1;
    }
};

//Zombie class that inherits from Character
class Zombie : public Character {
public:
    //Default constructor for Zombie
    Zombie() : Character() {}

    //Constructor for Zombie that takes position and gameMap as parameters
    Zombie(array<int, 2> pos, vector<vector<MapTile> > gameMap_) :
    Character(pos, gameMap_, CharacterType::ZOMBIE) {
        //Set stringChar as char of the character type
        stringChar = static_cast<char>(CharacterType::ZOMBIE);
    }

    //Function to remove 100 health from the zombie
    void removeHealth() {
        updateHealth(-100);
    }
};

//Resource class that inherits from Tile
class Resource : public Tile {
protected:
    //Declare and initialize variables
    ResourceType resourceType;

public:
    //Default constructor for Resource
    Resource() : Tile() {}

    //Constructor for Resource that takes position and resourceType as parameters
    Resource(array<int, 2> pos, ResourceType type) : Tile(pos), resourceType(type) {
        //Set stringChar as char of the resource type
        stringChar = static_cast<char>(type);
    };
};

//Ammo class that inherits from Resource
class Ammo : public Resource {
public:
    //Default constructor for Ammo
    Ammo() : Resource() {}

    //Constructor for Ammo that takes position as a parameter
    Ammo(array<int, 2> pos) : Resource(pos, ResourceType::AMMO) {}

    //Function to add ammo to the player
    void add(Player &player) {
        player.addAmmo();
    }
};

//Food class that inherits from Resource
class Food : public Resource {
public:
    //Default constructor for Food
    Food() : Resource() {}

    //Constructor for Food that takes position as a parameter
    Food(array<int, 2> pos) : Resource(pos, ResourceType::FOOD) {}

    //Function to add health to the player
    void add(Player &player) {
        player.addHealth();
    }
};

//Key class that inherits from Resource
class Key : public Resource {
public:
    //Default constructor for Key
    Key() : Resource() {}

    //Constructor for Key that takes position as a parameter
    Key(array<int, 2> pos) : Resource(pos, ResourceType::KEY) {}

    //Function to add a key to the player
    void add(Player &player) {
        player.addKey();
    }
};

//Game class
class Game {
private:
    //Declare and initialize variables
    GameState state = GameState::PLAYING;
    vector<vector<MapTile>> grid;
    Player player;
    vector<Zombie> enemies;
    vector<Food> food;
    vector<Ammo> ammo;
    vector<Key> keys;
    vector<string> isOccupiedList;
    int gridMaxX, gridMaxY;

public:
    //Function to check if the game is over or not
    bool gameOver() {
        return state == GameState::WON || state == GameState::LOST;
    }

    //Default constructor for Game
    Game(): Game(1) {}

    //Constructor for Game that takes difficulty as a parameter
    Game(int difficulty): player({0, 0}, grid) {
        //Initialize the size of the grid
        gridMaxX = 19;
        gridMaxY = 19;
        //Call createGrid function
        createGrid(20, 20);

        //Fill the map with zombies, ammo, food, keys, chests and traps based on the difficulty that the user selected
        switch (difficulty) {
            //Case for easy difficulty
            case 1:
                fillMap(4,6,6,
                    difficulty,difficulty,difficulty * 2);
                break;
                //Case for medium difficulty
            case 2:
                fillMap(6,6,6,
                    difficulty,difficulty,difficulty * 2);
                break;
                //Case for hard difficulty
            case 3:
                fillMap(8,4,4,
                    difficulty,difficulty,difficulty * 2);
                break;
        }
    }

    //Function to check whether a cell is occupied or not
    //Takes x and y coordinates as parameters
    bool isCellOccupied(int x, int y) {
        //Call toCoOrdinateString to get a string of the coordinates
        string coOrdinateString = toCoOrdinateString(x, y);
        //Check if the coordinate string is in the isOccupiedList
        for (string occupied : isOccupiedList) {
            //If the coordinate string is in the list then return true
            if (occupied == coOrdinateString) {
                return true;
            }
        }
        //If the coordinate string is not in the list then return false
        return false;
    }

    //Function to get a free grid tile
    array<int, 2> getFreeGridTile() {
        //Use the randomNumber function to get random x and y coordinates
        int x = randomNumber(0, gridMaxX);
        int y = randomNumber(0, gridMaxY);
        //Get the coordinate string for the x and y coordinates
        string coOrdinateString = toCoOrdinateString(x, y);
        //Check if the cell is occupied
        if (isCellOccupied(x, y)) {
            //If the cell is occupied then call the function again to get a new cell
            return getFreeGridTile();
        }
        //If the cell is not occupied then add the coordinate string to the isOccupiedList
        isOccupiedList.push_back(coOrdinateString);
        //Return the x and y coordinates as an array
        return {x, y};
    }

    //Function to add buildings to the grid
    void addBuilding() {
        //Use the randomNumber function to get random x and y coordinates
        int x = randomNumber(0, gridMaxX-1);
        int y = randomNumber(0, gridMaxY-1);

        //Check if any of the cells that the building will replace with walls are occupied
         if (isCellOccupied(x, y)
            || isCellOccupied(x + 1, y)
            || isCellOccupied(x, y + 1)
            || isCellOccupied(x + 1, y + 1)
            ) {
             //If any of the cells are occupied then call the function again to get new coordinates
            return addBuilding();
        }

        //Set the cells that the building will use to walls and add them to the isOccupiedList
        string buildingCoOrdinate1 = toCoOrdinateString(x, y);
        grid[x][y].setType(MapTileType::WALL);
        isOccupiedList.push_back(buildingCoOrdinate1);

        string buildingCoOrdinate2 = toCoOrdinateString(x + 1, y);
        grid[x+1][y].setType(MapTileType::WALL);
        isOccupiedList.push_back(buildingCoOrdinate2);

        string buildingCoOrdinate3 = toCoOrdinateString(x, y + 1);
        grid[x][y+1].setType(MapTileType::WALL);
        isOccupiedList.push_back(buildingCoOrdinate3);

        string buildingCoOrdinate4 = toCoOrdinateString(x + 1, y + 1);
        grid[x+1][y+1].setType(MapTileType::WALL);
        isOccupiedList.push_back(buildingCoOrdinate4);
    }

    //Function to check whether the player has reached the exit or not
    bool exitReached() {
        //Get the row and column of the player position
        int row = player.position[0];
        int col = player.position[1];
        //Check if the player position is the same as the end tile position
        //If so then return true
        return grid[row][col].getType() == MapTileType::END;
    }

    //Function to handle when the game is won
    void gameWin() {
        //Add 1000 points for reaching the exit
        player.addPoints(1000);
        //Add 100 points for each enemy left on the map
        //This is because the player must have avoided them
        for (int i = 0; i < enemies.size(); i++) {
            player.addPoints(100);
        }
        //Add 10 points for each move the player has left
        for (int i = 0; i < player.movesLeft; i++) {
            player.addPoints(10);
        }
        //Set the state of the game to WON
        state = GameState::WON;
        //Output that the player has won as well as their stats
        cout << "You Win!" << endl;
        cout << "Your health was " << player.health << endl;
        cout << "You had " << player.movesLeft << " moves left" << endl;
        cout << "You avoided " << enemies.size() << " enemies (+100 points for each one)" << endl;
        cout << "You scored " << player.points << " points" << endl;
    }

    //Function to handle when the game is lost
    void gameLose() {
        //Set the state of the game to LOST
        state = GameState::LOST;
        //Output that the player has lost as well as their stats
        cout << "You Lose" << endl;
        cout << "You scored " << player.points << " points" << endl;
    }

    //Function to move the zombies
    void moveZombies() {
        //For each enemy in the enemies vector
        for (Zombie &enemy: enemies) {
            //Use the randomNumber function to get a random number between 1 and 2
            int movementChance = randomNumber(1, 2);
            //If the random number is 1 then move the enemy in a random direction
            //If the random number is 2 then do not move the enemy
            //This gives each enemy a 50% chance to move each turn
            if (movementChance == 1) {
                //Use the randomNumber function to get a random number between 0 and 3
                int direction = randomNumber(0, 3);
                switch (direction) {
                    //If the random number is 0 then move the enemy right
                    case 0:
                        enemy.moveUp();
                        break;
                        //If the random number is 1 then move the enemy up
                    case 1:
                        enemy.moveLeft();
                        break;
                        //If the random number is 2 then move the enemy left
                    case 2:
                        enemy.moveDown();
                        break;
                        //If the random number is 3 then move the enemy down
                    case 3:
                        enemy.moveRight();
                        break;
                }
            }
        }
    }

    //Function to move the player
    //Takes keypress as a parameter
    void movePlayer(char keypress) {
        //Convert the keypress to uppercase
        char key = (char) toupper(keypress);
        switch (key) {
            //If key = W then move the player up
            case 'W':
                player.moveUp();
                break;
                //If key = A then move the player left
            case 'A':
                player.moveLeft();
                break;
                //If key = S then move the player down
            case 'S':
                player.moveDown();
                break;
                //If key = D then move the player right
            case 'D':
                player.moveRight();
                break;
                //If key is not W, A, S or D then do nothing
            default:
                break;
        }

        //Check if the player has stepped on a trap or chest
        //If the player has stepped on a trap then remove health
        if (grid[player.position[0]][player.position[1]].getType() == MapTileType::TRAP) {
            player.removeHealth();
            cout << "You stepped on a trap!" << endl;
            //If the player has stepped on a chest then check if they have a key
        } else if (grid[player.position[0]][player.position[1]].getType() == MapTileType::CHEST) {
            //If the player has a key then remove a key and add 5000 points
            if (player.keys > 0) {
                player.removeKey();
                player.addPoints(5000);
                //Set the chest tile to a road tile
                grid[player.position[0]][player.position[1]].setType(MapTileType::ROAD);
                cout << "You opened a chest!" << endl;
            }
        }
    }

    //Function to get the character for a tile and
    //Takes position as a parameter
    char getCharForTile(array<int, 2> position) {
        //For each enemy in the enemies vector
        for (int i = 0; i < enemies.size(); ++i) {
            //If the enemy position is the same as the position parameter
            if (enemies[i].position == position) {
                //If the player position is the same as an enemy position then remove health from the player
                if (enemies[i].position == player.position) {
                    player.removeHealth();
                    //Check if the player has any ammo
                    if (player.ammo > 0) {
                        //If the player has ammo then remove ammo from the player and remove the enemy from the enemies vector
                        player.removeAmmo();
                        enemies.erase(enemies.begin() + i);
                    }
                    //Return the player character
                    return player.stringChar;
                }
                //If the player position is not the same as an enemy then return the enemy character
                return enemies[i].stringChar;
            }
        }

        //For each ammo in the ammo vector
        for (int i = 0; i < ammo.size(); ++i) {
            //If the ammo position is the same as the position parameter
            if (ammo[i].position == position) {
                //If the player position is the same as an ammo position then add ammo to the player and remove the ammo from the ammo vector
                if (ammo[i].position == player.position) {
                    ammo[i].add(player);
                    ammo.erase(ammo.begin() + i);
                    return player.stringChar;
                }
                //If the player position is not the same as an ammo position then return the ammo character
                return ammo[i].stringChar;
            }
        }

        //For each food in the food vector
        for (int i = 0; i < food.size(); ++i) {
            //If the food position is the same as the position parameter
            if (food[i].position == position) {
                //If the player position is the same as a food position then add health to the player and remove the food from the food vector
                if (food[i].position == player.position) {
                    food[i].add(player);
                    food.erase(food.begin() + i);
                    return player.stringChar;
                }
                //If the player position is not the same as a food position then return the food character
                return food[i].stringChar;
            }
        }

        //For each key in the keys vector
        for (int i = 0; i < keys.size(); ++i) {
            //If the key position is the same as the position parameter
            if (keys[i].position == position) {
                //If the player position is the same as a key position then add a key to the player and remove the key from the key vector
                if (keys[i].position == player.position) {
                    keys[i].add(player);
                    keys.erase(keys.begin() + i);
                    return player.stringChar;
                }
                //If the player position is not the same as a key position then return the key character
                return keys[i].stringChar;
            }
        }

        //If the player position is the same as any tile position then return the player character
        if (player.position == position) {
            return player.stringChar;
        };
        //If the position is not occupied by any character or resource then return the tile character
        return grid[position[0]][position[1]].stringChar;
    }

    //Function to create the grid
    void createGrid(int rows, int columns) {
        //For each row add a new vector to the grid
        for (int x = 0; x < rows; ++x) {
            grid.push_back({});
            //For each column add a new MapTile to the grid
            for (int y = 0; y < columns; ++y) {
                grid[x].push_back(MapTile(x, y));
            }
        }

        //Declare and initialize variables for path generation
        int pathStartColumn = 0;
        int pathEndCol = columns-1;

        //Carve a path from start to end
        for (int x = 0; x < rows; ++x) {
            //Use the randomNumber function to get a random path length for the current row
            int pathLength = randomNumber(pathStartColumn, pathEndCol);
            for (int y = 0; y < columns; ++y) {
                //Check if the current column is within the path length
                if (y >= pathStartColumn && y <= pathLength) {
                    //If the current column is within the path length then set the tile to the PATH type and add it to the isOccupiedList
                    grid[x][y].setType(MapTileType::PATH);
                    isOccupiedList.push_back(toCoOrdinateString(x, y));
                }
            }
            //Set the pathStartCol as the pathLength for the next row
            pathStartColumn = pathLength;
        }

        //Add the start tile to the grid and set the tiles around it as occupied so that buildings cannot be placed there
        grid[0][0].setType(MapTileType::START);
        isOccupiedList.push_back(toCoOrdinateString(0,0));
        isOccupiedList.push_back(toCoOrdinateString(0,1));
        isOccupiedList.push_back(toCoOrdinateString(1,0));
        isOccupiedList.push_back(toCoOrdinateString(1,1));

        //Add the end tile to the grid and set the tiles around it as occupied so that buildings cannot be placed there
        grid[gridMaxX][gridMaxY].setType(MapTileType::END);
        isOccupiedList.push_back(toCoOrdinateString(gridMaxX,gridMaxY));
        isOccupiedList.push_back(toCoOrdinateString(gridMaxX+1,gridMaxY));
        isOccupiedList.push_back(toCoOrdinateString(gridMaxX,gridMaxY+1));
        isOccupiedList.push_back(toCoOrdinateString(gridMaxX+1,gridMaxY+1));
    }

    //Function to convert x and y coordinates to a string
    string toCoOrdinateString(int x, int y) {
        return to_string(x) + "," + to_string(y);
    }

    //Function to fill the map with zombies, ammo, food, keys, chests and traps
    void fillMap(int zombieAmount, int ammoAmount, int foodAmount, int keyAmount, int chestAmount, int trapAmount) {
        //Declare and initialize variables
        int totalCells = grid.size() * grid[0].size();
        double buildingMapCoverage = 0.2; //20% of the map should be buildings
        double cellsToUseForBuildings = totalCells * buildingMapCoverage;
        int buildingsToPlace = ceil(cellsToUseForBuildings / 4);

        //For each building to be placed call the addBuilding function
        for (int i = 0; i < buildingsToPlace; ++i) {
            addBuilding();
        }
        //For each zombie to be placed, place a zombie on a free grid tile
        for (int i = 0; i < zombieAmount; ++i) {
            array<int, 2> position = getFreeGridTile();
            enemies.push_back(Zombie(position, grid));
        }
        //For each food to be placed, place food on a free grid tile
        for (int i = 0; i < foodAmount; ++i) {
            array<int, 2> position = getFreeGridTile();
            food.push_back(Food(position));
        }
        //For each ammo to be placed, place an ammo on a free grid tile
        for (int i = 0; i < ammoAmount; ++i) {
            array<int, 2> position = getFreeGridTile();
            ammo.push_back(Ammo(position));
        }
        //For each key to be placed, place a key on a free grid tile
        for (int i = 0; i < keyAmount; ++i) {
            array<int, 2> position = getFreeGridTile();
            keys.push_back(Key(position));
        }
        //For each chest to be placed, place a chest on a free grid tile
        for (int i = 0; i < chestAmount; ++i) {
            array<int, 2> position = getFreeGridTile();
            grid[position[0]][position[1]].setType(MapTileType::CHEST);
        }
        //For each trap to be placed, place a trap on a free grid tile
        for (int i = 0; i < trapAmount; ++i) {
            array<int, 2> position = getFreeGridTile();
            grid[position[0]][position[1]].setType(MapTileType::TRAP);
        }
        //Initialize the player position at the start of the grid
        player = Player({0, 0}, grid);
    }

    //Function to create the upper and lower border of the grid
    string createUpperLowerBorder() {
        //Calculate the length of the border
        const int borderLength = grid[0].size() + 2;
        string upperLowerBorder;

        //If the border length is greater than 0 then create the border
        if (borderLength > 0) {
            //Reserve space for the border string to be outputted
            upperLowerBorder.reserve(borderLength * 2 - 1);
            //For each character in the border length add a '#' character to the border string
            for (int i = 0; i < borderLength; ++i) {
                if (i) upperLowerBorder.push_back(' ');
                upperLowerBorder.push_back('#');
            }
        }
        //Return the border string
        return upperLowerBorder;
    }

    //Function to print the grid
    void printGrid() {
        //Call createUpperLowerBorder to get the border string
        string border = createUpperLowerBorder();
        //Output the border string
        cout << border << endl;

        //For each row within the grid
        for (int x = 0; x < grid.size(); ++x) {
            //Output the left border
            cout << "# ";
            //For each column within the grid
            for (int y = 0; y < grid[0].size(); ++y) {
                //Call getCharForTile to get the character for the current tile
                char currentChar = getCharForTile({x, y});
                //Output the character for the current tile
                cout << currentChar;
                //Output a space if it is not the last column
                if (y + 1 < grid[0].size()) cout << ' ';
            }
            //Output the right border
            cout << " #" << endl;
        }
        //Output the border string again
        cout << border << endl;
        //Output the player stats
        cout << "Health: " << player.health << endl;
        cout << "Ammo: " << player.ammo << endl;
        cout << "Keys: " << player.keys << endl;
        cout << "Points: " << player.points << endl;
        cout << "Moves Left: " << player.movesLeft << endl;

        //Check if the player has reached the exit
        if (exitReached() == true) {
            //If the player has reached the exit then call the gameWin function
            gameWin();
            //Check if the player has run out of moves or health
        } else if (player.movesLeft == 0 || player.health == 0 || player.movesLeft < 0 || player.health < 0) {
            //If the player has run out of moves or health then call the gameLose function
            gameLose();
        };
    }

    //Function to get the grid
    vector<vector<MapTile> > getGrid() {
        //Return the grid
        return grid;
    }
};

//Main function
int main() {
    //Seed the random number generator
    srand(time(NULL));

    //Declare and initialize variables
    int rows = 20;
    int cols = 20;

    //Output the games title, icons and how to play
    cout << "---------------" << endl;
    cout << "| ZOMBIE GAME |" << endl;
    cout << "---------------" << endl;
    cout << "---------" << endl;
    cout << "| ICONS |" << endl;
    cout << "---------" << endl;
    cout << "Map Icons:" << endl;
    cout << "Start = S / End = E / Road = . / Wall = # / Trap = ," << endl;
    cout << "Character Icons:" << endl;
    cout << "Player = P / Zombie = Z" << endl;
    cout << "Resource Icons:" << endl;
    cout << "Chest = C / Food = F / Ammo = A / Key = K" << endl;
    cout << "---------------" << endl;
    cout << "| HOW TO PLAY |" << endl;
    cout << "---------------" << endl;
    cout << "- Avoid zombies or use your ammo to kill them" << endl;
    cout << "- Gain points by collecting food and ammo, unlocking chests with keys, killing zombies, and avoiding zombies" << endl;
    cout << "- Reach the exit" << endl;

    //Call the difficultyOption function and set the return value as difficulty
    int difficulty = difficultyOption();
    //Create a new game with the selected difficulty
    Game game(difficulty);

    //Display the difficulty
    cout << "Difficulty selected: " << difficulty << endl;

    //Game loop
    while (true) {
        //Print the grid
        game.printGrid();

        //Check if the game is over
        //If so then break the loop
        if (game.gameOver()) {break; }

        //Explain how to move
        cout << "Use W/A/S/D to move. Reach E to escape!" << endl;
        //Get the user input for movement
        char move;
        cin >> move;
        //Output the key the user pressed
        cout << "KeyPressed: " << move << endl;

        //Move the player based on the user input
        game.movePlayer(move);
        //Move the zombies
        game.moveZombies();
    }
    return 0;
}
