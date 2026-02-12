#include <iostream>
#include "Board.cpp"
#include <unordered_map>

int main() {
    //Declare players and file stream
    Player player1, player2;
    std::ifstream inputFile("characters.txt");

    //Intro text
    //Player 1 setup
    std::cout << "Welcome to the Game!" << std::endl;
    std::cout << "Player 1:" << std::endl;
    std::cout << "Enter your name!" << std::endl;
    std::cin >> player1.name;
    std::cout << "Hello, " << player1.name << "! Please select your character:" << std::endl;
    std::string line;
    if (inputFile.is_open()) {
        while (getline(inputFile, line)) {
            std::cout << line << std::endl;
        }
    }
    std::cin >> player1.characterSelection;
    while((player1.characterSelection != "Dr.Leo") && (player1.characterSelection != "Dr.Helix") && (player1.characterSelection != "Dr.Panthera") && (player1.characterSelection != "Dr.Adenine") && (player1.characterSelection != "Dr.K-mer")) {
        std::cout << "Invalid selection, please choose again:" << std::endl;
        std::cin >> player1.characterSelection;
    }
    std::cout << "\nPlayer 1 has selected: " << player1.characterSelection << std::endl;
    switch(player1.characterSelection[3]) {
        case 'L':
            player1.stats.experience = 5;
            player1.stats.accuracy = 500;
            player1.stats.efficiency = 500;
            player1.stats.insight = 1000;
            player1.stats.discoveryPoints = 20000;
            break;
        case 'H':
            player1.stats.experience = 8;
            player1.stats.accuracy = 900;
            player1.stats.efficiency = 600;
            player1.stats.insight = 600;
            player1.stats.discoveryPoints = 20000;
            break;
        case 'P':
            player1.stats.experience = 12;
            player1.stats.accuracy = 900;
            player1.stats.efficiency = 700;
            player1.stats.insight = 500;
            player1.stats.discoveryPoints = 20000;
            break;
        case 'A':
            player1.stats.experience = 7;
            player1.stats.accuracy = 600;
            player1.stats.efficiency = 500;
            player1.stats.insight = 900;
            player1.stats.discoveryPoints = 20000;
            break;
        case 'K':
            player1.stats.experience = 18;
            player1.stats.accuracy = 1000;
            player1.stats.efficiency = 500;
            player1.stats.insight = 500;
            player1.stats.discoveryPoints = 20000;
            break;
    }

    std::cout << "Will you be taking the Path of Training Fellowship or the Path of Direct Lab Assignment? (TF/DLA)" << std::endl;
    std::cin >> player1.pathType;
    while((player1.pathType != "TF") && (player1.pathType != "DLA")) {
        std::cout << "Invalid selection, please choose again:" << std::endl;
        std::cin >> player1.pathType;
    };

    if(player1.pathType == "TF") {
        player1.stats.discoveryPoints -= 5000;
        player1.stats.accuracy += 500;
        player1.stats.insight += 1000;
        player1.stats.efficiency += 500;
        std::cout << "Please select your advisor from the following list:" << std::endl;
        inputFile.close();
        inputFile.open("advisors.txt");
        if (inputFile.is_open()) {
            while (getline(inputFile, line)) {
                std::cout << line << std::endl;
            }
        }
        std::cin >> player1.advisor;
        while((player1.advisor != "Dr.Aliquot") && (player1.advisor != "Dr.Assembler") && (player1.advisor != "Dr.Pop-Gen") && (player1.advisor != "Dr.Bio-Script") && (player1.advisor != "Dr.Loci")) {
            std::cout << "Invalid selection, please choose again:" << std::endl;
            std::cin >> player1.advisor;
        }
        std::cout << "\nPlayer 1 has selected: " << player1.advisor << " as their advisor.\n" << std::endl;
    } else {
        player1.stats.discoveryPoints += 5000;
        player1.stats.accuracy += 200;
        player1.stats.insight += 200;
        player1.stats.efficiency += 200;
        player1.advisor = "None";
    }

    std::cout << "Player 1 is on the path of " << player1.pathType << "!\n" << std::endl;

    //Player 2 setup
    std::cout << "Player 2:" << std::endl;
    std::cout << "Enter your name!" << std::endl;
    std::cin >> player2.name;
    std::cout << "Hello, " << player2.name << "! Please select your character:" << std::endl;
    inputFile.close();
    inputFile.open("characters.txt");
    if (inputFile.is_open()) {
        while (getline(inputFile, line)) {
            std::cout << line << std::endl;
        }
        inputFile.close();
    }
    std::cin >> player2.characterSelection;
    while(((player2.characterSelection != "Dr.Leo") && (player2.characterSelection != "Dr.Helix") && (player2.characterSelection != "Dr.Panthera") && (player2.characterSelection != "Dr.Adenine") && (player2.characterSelection != "Dr.K-mer")) || (player2.characterSelection == player1.characterSelection)) {
        std::cout << "Invalid selection, please choose again:" << std::endl;
        std::cin >> player2.characterSelection;
    }
    std::cout << "\nPlayer 2 has selected: " << player2.characterSelection << std::endl;

    switch(player2.characterSelection[3]) {
        case 'L':
            player2.stats.experience = 5;
            player2.stats.accuracy = 500;
            player2.stats.efficiency = 500;
            player2.stats.insight = 1000;
            player2.stats.discoveryPoints = 20000;
            break;
        case 'H':
            player2.stats.experience = 8;
            player2.stats.accuracy = 900;
            player2.stats.efficiency = 600;
            player2.stats.insight = 600;
            player2.stats.discoveryPoints = 20000;
            break;
        case 'P':
            player2.stats.experience = 12;
            player2.stats.accuracy = 900;
            player2.stats.efficiency = 700;
            player2.stats.insight = 500;
            player2.stats.discoveryPoints = 20000;
            break;
        case 'A':
            player2.stats.experience = 7;
            player2.stats.accuracy = 600;
            player2.stats.efficiency = 500;
            player2.stats.insight = 900;
            player2.stats.discoveryPoints = 20000;
            break;
        case 'K':
            player2.stats.experience = 18;
            player2.stats.accuracy = 1000;
            player2.stats.efficiency = 500;
            player2.stats.insight = 500;
            player2.stats.discoveryPoints = 20000;
            break;
    }

    std::cout << "Will you be taking the Path of Training Fellowship or the Path of Direct Lab Assignment? (TF/DLA)" << std::endl;
    std::cin >> player2.pathType;
    while((player2.pathType != "TF") && (player2.pathType != "DLA")) {
        std::cout << "Invalid selection, please choose again:" << std::endl;
        std::cin >> player2.pathType;
    };
    if(player2.pathType == "TF") {
        player2.stats.discoveryPoints -= 5000;
        player2.stats.accuracy += 500;
        player2.stats.insight += 1000;
        player2.stats.efficiency += 500;
        inputFile.open("advisors.txt");
        std::cout << "Please select your advisor from the following list:" << std::endl;
        if (inputFile.is_open()) {
            while (getline(inputFile, line)) {
                std::cout << line << std::endl;
            }
        }
        std::cin >> player2.advisor;
        while((player2.advisor != "Dr.Aliquot") && (player2.advisor != "Dr.Assembler") && (player2.advisor != "Dr.Pop-Gen") && (player2.advisor != "Dr.Bio-Script") && (player2.advisor != "Dr.Loci")) {
            std::cout << "Invalid selection, please choose again:" << std::endl;
            std::cin >> player2.characterSelection;
        }
        std::cout << "\nPlayer 2 has selected: " << player2.advisor << " as their advisor.\n" << std::endl;
    } else {
        player2.stats.discoveryPoints += 5000;
        player2.stats.accuracy += 200;
        player2.stats.insight += 200;
        player2.stats.efficiency += 200;
    }

    std::cout << "Player 2 is on the path of " << player2.pathType << "!\n" << std::endl;

    if(player1.advisor == "Dr.Aliquot") {
        player1.badEventIgnore = true;
    }
    if(player2.advisor == "Dr.Aliquot") {
        player2.badEventIgnore = true;
    }

    if(player1.advisor == "Dr.Bio-Script") {
        player1.autoWinRiddles = true;
    }
    if(player2.advisor == "Dr.Bio-Script") {
        player2.autoWinRiddles = true;
    }

    std::unordered_map<std::string, std::string> advisorAbilities;
    advisorAbilities["Dr.Aliquot"] = "Ignore up to 2 bad random events that deduct Discovery Points.";
    advisorAbilities["Dr.Bio-Script"] = "Automatically answer riddles correctly.";
    advisorAbilities["Dr.Assembler"] = "Gain an extra 200 Experience Points on Blue tiles and Pink tiles.";
    advisorAbilities["Dr.Pop-Gen"] = "Gain an extra 200 Efficiency Points on Brown tiles and Blue tiles.";
    advisorAbilities["Dr.Loci"] = "Gain an extra 200 Accuracy Points on Pink tiles and Brown tiles.";

    std::unordered_map<char, std::string> pathHashMap;
    pathHashMap['0'] = "TF";
    pathHashMap['1'] = "DLA";
    
    std::unordered_map<char, std::string> advisorHashMap;
    advisorHashMap['0'] = "None";
    advisorHashMap['1'] = "Dr.Aliquot";
    advisorHashMap['2'] = "Dr.Assembler";
    advisorHashMap['3'] = "Dr.Pop-Gen";
    advisorHashMap['4'] = "Dr.Bio-Script";
    advisorHashMap['5'] = "Dr.Loci";
    inputFile.close();
    inputFile.open("random_events.txt");
    if (inputFile.is_open()) {
        while (getline(inputFile, line)) {
            if(line.length() < 4) {
                continue; // Skip malformed lines
            }
            if(pathHashMap[line[0]] == player1.pathType || advisorHashMap[line[2]] == player1.advisor) {
                player1.randomEvents.push_back(line);
            }
            if(pathHashMap[line[0]] == player2.pathType || advisorHashMap[line[2]] == player2.advisor) {
                player2.randomEvents.push_back(line);
            }
        }
        inputFile.close();
    }

    Board gameBoard;
    gameBoard.initializeBoard();
    gameBoard.displayBoard();

    std::cout << "Let the game begin!" << std::endl;

    bool gameOver = false;
    int movesLeft;
    srand(time(0));
    bool player1Won = false, player2Won = false;
    int userInput, secondaryInput;
    while (!gameOver) {
        userInput = 0;
        std::cout << "Now it's " << player1.name << "'s turn!" << std::endl;
        while(userInput != 5) {
            std::cout << "Here are your options:\n" << std::endl;
            inputFile.open("mainMenu.txt");
            if (inputFile.is_open()) {
                while (getline(inputFile, line)) {
                    std::cout << line << std::endl;
                }
                inputFile.close();
            }
            std::cin >> userInput;
            if(userInput == 1) {
                std::cout << "(1) Review Discover Points or (2) Review Trait stats?" << std::endl;
                std::cin >> secondaryInput;
                if(secondaryInput == 1) {
                    std::cout << player1.name << "'s Discovery Points: " << player1.stats.discoveryPoints << std::endl;
                    std::cout << player2.name << "'s Discovery Points: " << player2.stats.discoveryPoints << std::endl;
                } else if(secondaryInput == 2) {
                    std::cout << player1.name << "'s Stats - Experience: " << player1.stats.experience << ", Accuracy: " << player1.stats.accuracy << ", Efficiency: " << player1.stats.efficiency << ", Insight: " << player1.stats.insight << std::endl;
                    std::cout << player2.name << "'s Stats - Experience: " << player2.stats.experience << ", Accuracy: " << player2.stats.accuracy << ", Efficiency: " << player2.stats.efficiency << ", Insight: " << player2.stats.insight << std::endl;
                } else {
                    std::cout << "Invalid selection, please choose again:" << std::endl;
                }
            } else if(userInput == 2) {
                std::cout << "Your character is " << player1.characterSelection << " and your experience is " << player1.stats.experience << "." << std::endl;
            } else if(userInput == 3) {
                gameBoard.displayBoard();
            } else if(userInput == 4) {
                if(player1.advisor.length() > 0 && player1.advisor != "None") {
                    std::cout << advisorAbilities[player1.advisor] << std::endl;//Display advisor abilities based on advisor selected
                } else if(player1.advisor.length() > 0 && player1.advisor == "None") {
                        std::cout << player1.name << " has no advisor." << std::endl;
                } else {
                    std::cout << "Invalid Input" << std::endl;
                }
            } else if(userInput == 5) {
                movesLeft = rand() % 6 + 1;
                std::cout << player1.name << " rolled a " << movesLeft << "!" << std::endl;
                while(player1Won == false && movesLeft > 0) {
                    player1Won = gameBoard.movePlayer(0);
                    movesLeft--;
                }
                gameBoard.triggerTileEvent(0, player1);
                gameBoard.displayBoard();
                if (player1Won) {
                    gameOver = true;
                }
            } else {
                std::cout << "Invalid selection, please choose again:" << std::endl;
            }
        }

        std::cout << "Now it's " << player2.name << "'s turn!" << std::endl;
        userInput = 0;
        while(userInput != 5) {
            std::cout << "Here are your options:\n" << std::endl;
            inputFile.open("mainMenu.txt");
            if (inputFile.is_open()) {
                while (getline(inputFile, line)) {
                    std::cout << line << std::endl;
                }
                inputFile.close();
            }
            std::cin >> userInput;
            if(userInput == 1) {
                std::cout << "(1) Review Discover Points or (2) Review Trait stats?" << std::endl;
                std::cin >> secondaryInput;
                if(secondaryInput == 1) {
                    std::cout << player1.name << "'s Discovery Points: " << player1.stats.discoveryPoints << std::endl;
                    std::cout << player2.name << "'s Discovery Points: " << player2.stats.discoveryPoints << std::endl;
                } else if(secondaryInput == 2) {
                    std::cout << player1.name << "'s Stats - Experience: " << player1.stats.experience << ", Accuracy: " << player1.stats.accuracy << ", Efficiency: " << player1.stats.efficiency << ", Insight: " << player1.stats.insight << std::endl;
                    std::cout << player2.name << "'s Stats - Experience: " << player2.stats.experience << ", Accuracy: " << player2.stats.accuracy << ", Efficiency: " << player2.stats.efficiency << ", Insight: " << player2.stats.insight << std::endl;
                } else {
                    std::cout << "Invalid selection, please choose again:" << std::endl;
                }
            } else if(userInput == 2) {
                std::cout << "Your character is " << player2.characterSelection << " and your experience is " << player2.stats.experience << "." << std::endl;
            } else if(userInput == 3) {
                gameBoard.displayBoard();
            } else if(userInput == 4) {
                if(player2.advisor.length() > 0 && player2.advisor != "None") {
                    std::cout << advisorAbilities[player2.advisor] << std::endl;//Display advisor abilities based on advisor selected
                } else if(player2.advisor.length() > 0 && player2.advisor == "None") {
                        std::cout << player2.name << " has no advisor." << std::endl;
                } else {
                    std::cout << "Invalid Input" << std::endl;
                }
            } else if(userInput == 5) {
                movesLeft = rand() % 6 + 1;
                std::cout << player2.name << " rolled a " << movesLeft << "!" << std::endl;
                while(player2Won == false && movesLeft > 0) {
                    player2Won = gameBoard.movePlayer(1);
                    movesLeft--;
                }
                gameBoard.triggerTileEvent(1, player2);
                gameBoard.displayBoard();
                if (player2Won) {
                    gameOver = true;
                }
            } else {
                std::cout << "Invalid selection, please choose again:" << std::endl;
            }
        }
    }
    if (player1Won) {
        int player1Score = player1.stats.discoveryPoints + (10 * (player1.stats.experience + player1.stats.accuracy + player1.stats.efficiency + player1.stats.insight));
        int player2Score = player2.stats.discoveryPoints + (10 * (player2.stats.experience + player2.stats.accuracy + player2.stats.efficiency + player2.stats.insight));
        std::cout << player1.name << " has reached the end. Here's the results!" << std::endl;
        std::cout << player1.name << "'s final score: " << player1Score << std::endl;
        std::cout << player2.name << "'s final score: " << player2Score << std::endl;
    } else {
        int player1Score = player1.stats.discoveryPoints + (10 * (player1.stats.experience + player1.stats.accuracy + player1.stats.efficiency + player1.stats.insight));
        int player2Score = player2.stats.discoveryPoints + (10 * (player2.stats.experience + player2.stats.accuracy + player2.stats.efficiency + player2.stats.insight));
        std::cout << player2.name << " has reached the end. Here's the results!" << std::endl;
        std::cout << player2.name << "'s final score: " << player2Score << std::endl;
        std::cout << player1.name << "'s final score: " << player1Score << std::endl;
        gameOver = true;
    }

    return 0;
}