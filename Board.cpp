// Source file calling the header file
#include "Board.h"
// Recall we use this preprocessor directive for rand() and srand()
#include <cstdlib>
// Similarly, we use this one for time() (The seed for random)
#include <ctime>
#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <fstream>

// Each of the following defines a macro
// Essentially nicenames to use instead of the corresponding escape sequence ('\') 
#define ORANGE "\033[48;2;230;115;0m"
#define GREY "\033[48;2;128;128;128m"
#define GREEN "\033[48;2;34;139;34m"
#define BLUE "\033[48;2;10;10;230m"
#define PINK "\033[48;2;255;105;180m"
#define BROWN "\033[48;2;139;69;19m"
#define RED "\033[48;2;230;10;10m"
#define PURPLE "\033[48;2;128;0;128m"
#define RESET "\033[0m"

using namespace std;

// =========================== Constructor ===========================

Board::Board() {
    // Creates two players
    _player_count = _MAX_PLAYERS;

    // Initialize player's position
    for (int i = 0; i < _player_count; i++) {
        _player_position[i] = 0;
    }

    // Fill both lanes
    initializeBoard();
}

// =========================== Private Member Functions ===========================

void Board::initializeTiles(int player_index) {
    Tile tile;
    int green_count = 0;
    // Recall 52 from header file
    int total_tiles = _BOARD_SIZE;

    for (int i = 0; i < total_tiles; i++) {
        // Set the last tile as Orange for the finish line
        if (i == total_tiles - 1) {
            tile.color = 'O';
        } 
        // Set the first tile as Grey for the starting line
        else if (i == 0) {
            tile.color = 'Y';
        } 
        // Hard-coded target of 30 green tiles
        // Probablisitic method to spread out the green tiles randomly
        else if (green_count < 30 && (rand() % (total_tiles - i) < 30 - green_count)) {
            tile.color = 'G';
            green_count++;
        }
        // Randomly assign one of the other colors: Blue, Pink, Brown, Red, Purple
        else {
            int color_choice = rand() % 5;
            switch (color_choice) {
                case 0:
                    tile.color = 'B'; // Blue
                    break;
                case 1:
                    tile.color = 'P'; // Pink
                    break;
                case 2:
                    tile.color = 'T'; // Brown
                    break;
                case 3:
                    tile.color = 'R'; // Red
                    break;
                case 4:
                    tile.color = 'U'; // Purple
                    break;
            }
        }

        // Assign the tile to the board for the specified lane/player 1 or 2
        // Recall i refers to tile 0 to 51
        _tiles[player_index][i] = tile;
    }
}

bool Board::isPlayerOnTile(int player_index, int pos) {
    if (_player_position[player_index] == pos) {
        return true;
    }
    return false;
}

void Board::displayTile(int player_index, int pos) {
    string color = "";
    int player = isPlayerOnTile(player_index, pos);

    // Using the defined nicenames above
    switch(_tiles[player_index][pos].color) {
        case 'O': color = ORANGE; break;
        case 'Y': color = GREY; break;
        case 'G': color = GREEN; break;
        case 'B': color = BLUE; break;
        case 'P': color = PINK; break;
        case 'T': color = BROWN; break;
        case 'R': color = RED; break;
        case 'U': color = PURPLE; break;
    }

    // Template for displaying a tile: <line filler space> <color start> |<player symbol or blank space>| <reset color> <line filler space> <endl>
    if (player == true) {
        cout << color << "|" << (player_index + 1) << "|" << RESET;
    }
    else {
        cout << color << "| |" << RESET;
    }
}

// =========================== Public Member Functions ===========================

void Board::initializeBoard() {
    for (int i = 0; i < 2; i++) {
        // This ensures each lane (or each player) has a unique tile distribution
        initializeTiles(i);
    }
}

void Board::displayTrack(int player_index) {
    for (int i = 0; i < _BOARD_SIZE; i++) {
        displayTile(player_index, i);
    }
    cout << endl;
}

void Board::displayBoard() {
    for (int i = 0; i < 2; i++) {
        displayTrack(i);
        if (i == 0) {
            cout << endl; // Add an extra line between the two lanes
        }
    }
}

bool Board::movePlayer(int player_index) {
    // Increment player position by 1
    _player_position[player_index]++;

    // Player reached last tile
    if (_player_position[player_index] == _BOARD_SIZE - 1) {
        return true;
    }

    return false;
}

int Board::getPlayerPosition(int player_index) const {
    if (player_index >= 0 && player_index <= _player_count) {
        return _player_position[player_index];
    }
    return -1;
}

void Board::triggerTileEvent(int player_index, Player &player) {
    char tileColor = this->_tiles[0][getPlayerPosition(player_index) - 1].color;
    if(tileColor == 'G'){
        //Select a random event from the player's randomEvents vector
        if(player.randomEvents.empty()) {
            std::cout << "No events available for this player." << std::endl;
            return;
        }
        if(rand() % 2 == 0) {
            std::string selectedEvent = player.randomEvents[rand() % static_cast<int>(player.randomEvents.size())];

            //Split the selectedEvent string into tokens based on the '|' delimiter
            std::vector<std::string> tokens;
            std::stringstream ss(selectedEvent);
            std::string item;

            while (std::getline(ss, item, '|')) {
                tokens.push_back(item); // Empty tokens are allowed
            }


            std::cout << "You landed on a Green tile! Event triggered: " << tokens[2] << std::endl;
            if(player.badEventIgnore && tokens[3][0] == '-' && player.badEventsIgnored < 2) {
                std::cout << "Dr.Aliquot has gotten you out of this sticky situation!" << std::endl;
                player.badEventsIgnored++;
                return;
            }
            if(tokens[3][0] == '-') {
                std::cout << "You lost " << tokens[3].substr(1) << " Discovery Points!" << std::endl;
            } else {
                std::cout << "You gained " << tokens[3] << " Discovery Points!" << std::endl;
            }
            player.stats.discoveryPoints += std::stoi(tokens[3]);
        }
    }else if(tileColor == 'U'){
        std::cout << "You landed on a Purple tile, time for a test of wits! Land here, and youll face a riddle randomly pulled from riddles.txt file. Answer correctly, and youll earn a boost of 500 Points to the Insight Points. Your cleverness pays off!" << std::endl;
        
        //Read riddles from file
        std::ifstream riddleFile("riddles.txt");
        int riddleLine = rand() % 25 + 1; //Assuming there are 26 riddles in the file
        std::string line;
        int currentLine = 0;
        while(std::getline(riddleFile, line)) {
            currentLine++;
            if(currentLine == riddleLine) {
                std::string riddle = line.substr(0, line.find('|'));
                std::string answer = line.substr(line.find('|') + 1);
                std::string userAnswer;
                std::cout << "Riddle: " << riddle << std::endl;
                if(player.autoWinRiddles) {
                    std::cout << "Dr.Bio-Script has helped you solve the riddle automatically and answered " << answer << " and its correct!" << std::endl;
                    std::cout << "Correct! You earn 400 Insight Points!" << std::endl;
                    player.stats.insight += 400;
                    return;
                }
                std::cout << "Your answer: ";
                std::cin >> userAnswer;
                if(userAnswer == answer) {
                    std::cout << "Correct! You earn 400 Insight Points!" << std::endl;
                    player.stats.insight += 400;
                } else {
                    std::cout << "Incorrect. The correct answer was: " << answer << std::endl;
                }
                break;
            }
        }
    }else if(tileColor == 'B'){
        if(player.advisor == "Dr.Assembler") {
            std::cout << "You landed on a Blue tile!" << std::endl;
            player.stats.experience += 200;
            std::cout << "Dr.Assembler grants you an 200 Experience Points!" << std::endl;
        } else if(player.advisor == "Dr.Pop-Gen") {
            std::cout << "You landed on a Brown tile!" << std::endl;
            player.stats.efficiency += 200;
            std::cout << "Dr.Pop-Gen grants you an 200 Efficiency Points!" << std::endl;
        }
    }else if(tileColor == 'P'){
        if(player.advisor == "Dr.Loci") {
            std::cout << "You landed on a Pink tile!" << std::endl;
            player.stats.accuracy += 200;
            std::cout << "Dr.Loci grants you an 200 Accuracy Points!" << std::endl;
        } else if(player.advisor == "Dr.Assembler") {
            std::cout << "You landed on a Brown tile!" << std::endl;
            player.stats.efficiency += 200;
            std::cout << "Dr.Assembler grants you an 200 Efficiency Points!" << std::endl;
        }
    }else if(tileColor == 'T'){
        if(player.advisor == "Dr.Pop-Gen") {
            std::cout << "You landed on a Brown tile!" << std::endl;
            player.stats.efficiency += 200;
            std::cout << "Dr.Pop-Gen grants you an 200 Efficiency Points!" << std::endl;
        } else if(player.advisor == "Dr.Loci") {
            std::cout << "You landed on a Brown tile!" << std::endl;
            player.stats.efficiency += 200;
            std::cout << "Dr.Loci grants you an 200 Efficiency Points!" << std::endl;
        }
    }
}