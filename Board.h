// Recognized as "include guards"
// Prevent the board header file from being used more than once
#ifndef BOARD_H
#define BOARD_H

#include "Tile.h"
#include <vector>
#include <string>

struct characterStats {
    int discoveryPoints;
    int experience;
    int accuracy;
    int efficiency;
    int insight;
};

struct Player {
    std::string name;
    std::string characterSelection;
    std::string pathType;
    std::string advisor;
    characterStats stats;
    std::vector<std::string> randomEvents;
    bool badEventIgnore = false;
    int badEventsIgnored = 0;
    bool autoWinRiddles = false;
};

/*Player::Player() {
    name = "";
    characterSelection = "";
    pathType = "";
    advisor = "";
    stats = {0, 0, 0, 0, 0};
    randomEvents = {};
}*/

class Board {
    private:
        // Static in this context: Belongs to the class, not each object
        static const int _BOARD_SIZE = 52;
        static const int _MAX_PLAYERS = 2;

        // Composition!
        Tile _tiles[2][_BOARD_SIZE];

        int _player_count;
        int _player_position[_MAX_PLAYERS];

        void initializeTiles(int player_index);
        bool isPlayerOnTile(int player_index, int pos);
        void displayTile(int player_index, int pos);

    public:
        // Default Constructor
        Board();

        void initializeBoard();
        void displayTrack(int player_index);
        void displayBoard();
        bool movePlayer(int player_index);
        // Recall we can use const for getter functions
        int getPlayerPosition(int player_index) const;
        void triggerTileEvent(int player_index, Player &player);
};

#endif