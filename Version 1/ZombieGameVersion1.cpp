#include <iostream>
using namespace std;

//Set the size of map
const int width = 20;
const int height = 20;

//Set player starting position
int playerX = 0;
int playerY = 0;

//Tile class for the playable area
class tile{
    protected:
    int positionX, positionY;
    int type; //Type of tile such as empty, building, or road
    bool walkable; //Boolean that states if the player can walk on the tile or not

    public:
    char displayString;
    bool getWalkable(){
        return walkable;
    }
};

//set playable area as a 2D array of tile pointers
tile* playArea[height][width];

class buildingTile : public tile{
    public:
    buildingTile(){
        type = 1;
        walkable = false;
        displayString = '#';
    }
};

class lockedBuildingTile : public buildingTile{
    public:
    lockedBuildingTile(){
        type = 2;
        walkable = false;
        displayString = 'L';
    }
};

class roadTile : public tile{
    public:
    roadTile(){
        type = 3;
        walkable = true;
        displayString = '.';
    }
};

class healthPack : public roadTile{
    public:
    healthPack(){
        type = 4;
        displayString = 'F';
    }
};

class ammo : public roadTile{
    public:
    ammo(){
        type = 5;
        displayString = 'A';
    }
};

class key : public roadTile{
    public:
    key(){
        type = 6;
        displayString = 'K';
    }
};

void setPath(){
        int positionX = 0, positionY = 0;
        while(positionX != width - 1 && positionY != height - 1){
            if(positionX == width - 1){
                positionY++;
                delete playArea[positionY][positionX];
                playArea[positionY][positionX] = new roadTile();
            } else if(positionY == height - 1){
                positionX++;
                delete playArea[positionY][positionX];
                playArea[positionY][positionX] = new roadTile();
            } else{
                int option = rand() % 2;
                switch(option){
                    case 0:
                    positionX++;
                    delete playArea[positionY][positionX];
                    playArea[positionY][positionX] = new roadTile();
                    break;
                    case 1:
                    positionY++;
                    delete playArea[positionY][positionX];
                    playArea[positionY][positionX] = new roadTile();
                    break;
                }
            }
        }
    }

//Generate the map
void generateMap() {
    //Ensure that the starting tile and the exit tile can only be road tiles
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if ((i == 0 && j == 0) || (i == height - 1 && j == width - 1)) {
                playArea[i][j] = new roadTile;
                continue;
            }
            int tilePlacement = rand() % 3;
            if (tilePlacement == 0){
                bool isOpen = rand() % 20 == 0;
                if (isOpen) {
                    playArea[i][j] = new lockedBuildingTile;
                } else {
                    playArea[i][j] = new buildingTile;
                }
            } else {
                bool isResourceTile = rand() % 10 == 0;
                if (isResourceTile) {
                    int option = rand() % 2;
                    switch(option){
                        case 0:
                        playArea[i][j] = new healthPack;
                        break;
                        case 1:
                        playArea[i][j] = new ammo;
                        break;
                    }
                } else {
                    bool isKey = rand() % 80 == 0;
                    if (isKey) {
                        playArea[i][j] = new key;
                    } else {
                        playArea[i][j] = new roadTile;
                    }
                }
            }
        }
    }
    setPath();
    playArea[0][0]->displayString = 'P'; //Player start
    playArea[height - 1][width - 1]->displayString = 'E'; //Exit
}

void printMap() {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            cout << playArea[i][j]->displayString << ' ';
        }
        cout << endl;
    }
}

void movePlayer(char move) {
    //Remove player from current position
    playArea[playerX][playerY]->displayString = '.';

    bool canMoveTo[4] = {
        playArea[max(0, playerX - 1)][playerY]->getWalkable(),
        playArea[min(height - 1, playerX + 1)][playerY]->getWalkable(),
        playArea[playerX][max(0, playerY - 1)]->getWalkable(),
        playArea[playerX][min(width - 1, playerY + 1)]->getWalkable()
    };

    // Update position based on input
    if (move == 'W' && canMoveTo[0]) playerX = max(0, playerX - 1);
    if (move == 'S' && canMoveTo[1]) playerX = min(height - 1, playerX + 1);
    if (move == 'A' && canMoveTo[2]) playerY = max(0, playerY - 1);
    if (move == 'D' && canMoveTo[3]) playerY = min(width - 1, playerY + 1);

    //Place player in new position
    playArea[playerX][playerY]->displayString = 'P';
}

int main() {
    srand(time(0));
    generateMap();

    while (true) {
        printMap();
        cout << "Use W/A/S/D to move. Reach E to escape!" << endl;

        //Check win condition
        if (playerX == height - 1 && playerY == width - 1) {
            cout << "You reached the exit. Game Over!" << endl;
            break;
        }

        char move;
        cin >> move;
        move = (char)toupper(move);
        movePlayer(move);

        system("cls"); //For Linux/Mac to clear screen; use "cls" on Windows
    }

    return 0;
}
