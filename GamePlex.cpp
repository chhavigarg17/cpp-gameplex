#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>
#include <cstdlib>
#include <cctype>
#include <unordered_set>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <limits>
#include <chrono>
#include <climits>
#include <iomanip>
#include <cmath>
#include <cstring>
#include <windows.h>

using namespace std;
using namespace std::chrono;

vector<pair<string, int>> leaderboard;
vector<int> coins;  
vector<vector<int>> dp;  

vector<int> generateCoins(int n) {
    vector<int> coins(n);
    for (int i = 0; i < n; ++i) {
        coins[i] = rand() % 10 + 1;  // Random values between 1 and 10
    }
    return coins;
}

void printCoins(const vector<int>& coins) {
    for (int i = 0; i < coins.size(); ++i) {
        cout << coins[i] << " ";
    }
    cout << endl;
}

vector<vector<int>> calculateDP(const vector<int>& coins) {
    int n = coins.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));

    for (int gap = 0; gap < n; ++gap) {
        for (int i = 0, j = gap; j < n; ++i, ++j) {
            if (gap == 0) {
                dp[i][j] = coins[i];
            } else if (gap == 1) {
                dp[i][j] = max(coins[i], coins[j]);
            } else {
                dp[i][j] = max(coins[i] + min(dp[i+2][j], dp[i+1][j-1]), coins[j] + min(dp[i+1][j-1], dp[i][j-2]));
            }
        }
    }
    return dp;
}

void displayDPTable(const vector<vector<int>>& dp) {
    int n = dp.size();
    cout << "DP Table:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << setw(5) << dp[i][j] << " ";
        }
        cout << endl;
    }
}

void playTwoPlayerGame() {
    if (coins.empty()) {
        cout << "No coins array generated. Please create a coins array first.\n";
        return;
    }

    vector<int> gameCoins = coins;

    string player1, player2;
    int n = gameCoins.size();
    
    cout << "Enter name of Player 1: ";
    cin >> player1;
    cout << "Enter name of Player 2: ";
    cin >> player2;

    cout << "Generated coins: ";
    printCoins(gameCoins);

    dp = calculateDP(coins);

    int turn = 0; // 0 -> Player 1, 1 -> Player 2
    int score1 = 0, score2 = 0;
    while (!gameCoins.empty()) {
        int choice;
        cout << "Current coins: ";
        printCoins(gameCoins);

        if (turn == 0) {
            cout << player1 << "'s turn. Choose 1 for left or 2 for right: ";
            cin >> choice;
            if (choice == 1) {
                score1 += gameCoins[0];
                gameCoins.erase(gameCoins.begin());
            } else if (choice == 2) {
                score1 += gameCoins.back();
                gameCoins.pop_back();
            }
        } else {
            cout << player2 << "'s turn. Choose 1 for left or 2 for right: ";
            cin >> choice;
            if (choice == 1) {
                score2 += gameCoins[0];
                gameCoins.erase(gameCoins.begin());
            } else if (choice == 2) {
                score2 += gameCoins.back();
                gameCoins.pop_back();
            }
        }
        turn = 1 - turn;
    }

    cout << player1 << " Score: " << score1 << endl;
    cout << player2 << " Score: " << score2 << endl;

    if (score1 > score2) {
        cout << player1 << " wins!" << endl;
        leaderboard.push_back({player1, score1});
        leaderboard.push_back({player2, score2});
    } else if (score2 > score1) {
        cout << player2 << " wins!" << endl;
        leaderboard.push_back({player1, score1});
        leaderboard.push_back({player2, score2});
    } else {
        cout << "It's a tie!" << endl;
    }
}

void playVsComputer() {
    if (coins.empty()) {
        cout << "No coins array generated. Please create a coins array first.\n";
        return;
    }

    vector<int> gameCoins = coins;

    string player1 = "Player", player2 = "Computer";
    int n = gameCoins.size();
    
    cout << "Generated coins: ";
    printCoins(gameCoins);

    dp = calculateDP(coins);

    int turn = 0; // 0 -> Player, 1 -> Computer
    int score1 = 0, score2 = 0;
    while (!gameCoins.empty()) {
        int choice;
        cout << "Current coins: ";
        printCoins(gameCoins);

        if (turn == 0) {
            cout << player1 << "'s turn. Choose 1 for left or 2 for right: ";
            cin >> choice;
            if (choice == 1) {
                score1 += gameCoins[0];
                gameCoins.erase(gameCoins.begin());
            } else if (choice == 2) {
                score1 += gameCoins.back();
                gameCoins.pop_back();
            }
        } else {
            cout << player2 << "'s turn. The computer chooses randomly...\n";
            choice = rand() % 2 + 1;  
            if (choice == 1) {
                score2 += gameCoins[0];
                gameCoins.erase(gameCoins.begin());
            } else if (choice == 2) {
                score2 += gameCoins.back();
                gameCoins.pop_back();
            }
        }
        turn = 1 - turn;
    }

    cout << player1 << " Score: " << score1 << endl;
    cout << player2 << " Score: " << score2 << endl;

    if (score1 > score2) {
        cout << player1 << " wins!" << endl;
        leaderboard.push_back({player1, score1});
        leaderboard.push_back({player2, score2});
    } else if (score2 > score1) {
        cout << player2 << " wins!" << endl;
        leaderboard.push_back({player1, score1});
        leaderboard.push_back({player2, score2});
    } else {
        cout << "It's a tie!" << endl;
    }
}

void displayLeaderboard() {
    cout << "Leaderboard:\n";
    for (auto& entry : leaderboard) {
        cout << entry.first << " - " << entry.second << " points\n";
    }
}

void createCoinsArray() {
    int difficulty;
    cout << "Select difficulty level:\n";
    cout << "1. Easy (8 to 10 coins)\n";
    cout << "2. Medium (11 to 15 coins)\n";
    cout << "3. Hard (16 to 20 coins)\n";
    cout << "Enter your choice: ";
    cin >> difficulty;

    int numCoins = 0;
    switch (difficulty) {
        case 1:
            numCoins = rand() % 3 + 8;  
            break;
        case 2:
            numCoins = rand() % 5 + 11; 
            break;
        case 3:
            numCoins = rand() % 5 + 16; 
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
            return;
    }

    coins = generateCoins(numCoins);
    cout << "Generated " << numCoins << " coins: ";
    printCoins(coins);

    dp = calculateDP(coins);
}

void playcoincollector() 
{
    srand(time(0));  // Initialize random seed

    while (true) {
        cout << "\nMenu:\n";
        cout << "1. Create Coins Array\n";
        cout << "2. Play 2 Players Game\n";
        cout << "3. Play Against Computer\n";
        cout << "4. View Leaderboard\n";
        cout << "5. Display DP Table\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                createCoinsArray();
                break;
            case 2:
                playTwoPlayerGame();
                break;
            case 3:
                playVsComputer();
                break;
            case 4:
                displayLeaderboard();
                break;
            case 5: {
                if (coins.empty()) {
                    cout << "No coins array generated. Please create a coins array first.\n";
                    break;
                }
                displayDPTable(dp);
                break;
            }
            case 6:
                return;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }

    return;
}



map<string, vector<string>> categoryWords = {
    {"Animals", {"LION", "TIGER", "BEAR", "ELEPHANT", "GIRAFFE", "ZEBRA", "MONKEY", "KANGAROO", "RHINO", "HIPPO"}},
    {"Food", {"PIZZA", "PASTA", "SUSHI", "BURGER", "SALAD", "STEAK", "TACO", "RAMEN", "CURRY", "NOODLES"}},
    {"Countries", {"CANADA", "BRAZIL", "JAPAN", "INDIA", "ITALY", "EGYPT", "CHILE", "GREECE", "SPAIN", "QATAR"}},
    {"Sports", {"SOCCER", "TENNIS", "HOCKEY", "GOLF", "RUGBY", "CRICKET", "BOXING", "KARATE", "JUDO", "SKIING"}},
    {"Technology", {"LAPTOP", "MOBILE", "TABLET", "DRONE", "ROBOT", "WIFI", "EMAIL", "SERVER", "CODING", "PYTHON"}}};

map<string, int> scoreboard;

void loadScoreboard() {
    ifstream file("scoreboard.txt");
    if (!file.is_open()) return;

    string name;
    int score;
    while (file >> name >> score) {
        scoreboard[name] = score;
    }
    file.close();
}

void saveScoreboard() {
    ofstream file("scoreboard.txt");
    for (const auto &entry : scoreboard) {
        file << entry.first << " " << entry.second << "\n";
    }
    file.close();
}

class WordGrid {
private:
    vector<vector<char>> grid;
    int size;
    unordered_set<string> foundWords;
    string currentCategory;
    vector<string> categoryWordList;
    vector<string> successfullyPlacedWords;
    int difficulty;

    vector<int> computeFailureFunction(const string &pattern) const {
        vector<int> failure(pattern.length(), 0);
        int j = 0;
        
        for (int i = 1; i < pattern.length(); i++) {
            while (j > 0 && pattern[i] != pattern[j]) {
                j = failure[j - 1];
            }
            if (pattern[i] == pattern[j]) {
                j++;
                failure[i] = j;
            } else {
                failure[i] = 0;
            }
        }
        return failure;
    }

    bool kmpSearch(int row, int col, char direction, const string &word) const {
        string upperWord = word;
        transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);
        
        vector<int> failure = computeFailureFunction(upperWord);
        int j = 0; // index for word
        
        int currentRow = row;
        int currentCol = col;
        int steps = 0;
        
        while (steps < size * size) {
            if (currentRow < 0 || currentRow >= size || currentCol < 0 || currentCol >= size) {
                break; // Out of bounds
            }
            
            char gridChar = toupper(grid[currentRow][currentCol]);
            
            while (j > 0 && gridChar != upperWord[j]) {
                j = failure[j - 1];
            }
            
            if (gridChar == upperWord[j]) {
                j++;
            }
            
            if (j == upperWord.length()) {
                return true; // Found the word
            }
            
            switch (toupper(direction)) {
                case 'H': currentCol++; break;
                case 'V': currentRow++; break;
                case 'D': currentRow++; currentCol++; break;
                case 'R': currentCol--; break;
                case 'U': currentRow--; break;
                case 'B': currentRow++; currentCol--; break;
            }
            steps++;
        }
        
        return false;
    }

    bool canPlaceWord(int row, int col, char direction, const string &word) {
        if (!isValidPosition(row, col, direction, word.length())) {
            return false;
        }

        for (int i = 0; i < word.length(); i++) {
            int r = row, c = col;
            switch (toupper(direction)) {
                case 'H': c += i; break;
                case 'V': r += i; break;
                case 'D': r += i; c += i; break;
                case 'B': r += i; c -= i; break;
                case 'R': c -= i; break;
                case 'U': r -= i; break;
            }

            if (grid[r][c] != ' ' && toupper(grid[r][c]) != toupper(word[i])) {
                return false;
            }
        }

        vector<pair<int, int>> modifiedCells;
        for (int i = 0; i < word.length(); i++) {
            int r = row, c = col;
            switch (toupper(direction)) {
                case 'H': c += i; break;
                case 'V': r += i; break;
                case 'D': r += i; c += i; break;
                case 'B': r += i; c -= i; break;
                case 'R': c -= i; break;
                case 'U': r -= i; break;
            }

            if (grid[r][c] == ' ') {
                grid[r][c] = toupper(word[i]);
                modifiedCells.emplace_back(r, c);
            }
        }

        bool createsUnwantedWords = false;
        for (const auto &cell : modifiedCells) {
            for (char dir : {'H', 'V', 'D', 'R', 'U', 'B'}) {
                for (const auto &existingWord : successfullyPlacedWords) {
                    if (kmpSearch(cell.first, cell.second, dir, existingWord)) {
                        createsUnwantedWords = true;
                        break;
                    }
                }
                if (createsUnwantedWords) break;
            }
            if (createsUnwantedWords) break;
        }

        for (const auto &cell : modifiedCells) {
            grid[cell.first][cell.second] = ' ';
        }

        return !createsUnwantedWords;
    }

    bool tryPlaceDirection(const string &word, char direction) {
        for (int attempts = 0; attempts < 10; attempts++) {
            int row, col;
            switch (toupper(direction)) {
                case 'H': // Horizontal
                    row = rand() % size;
                    col = rand() % (size - word.length() + 1);
                    break;
                case 'V': // Vertical
                    row = rand() % (size - word.length() + 1);
                    col = rand() % size;
                    break;
                case 'D': 
                    row = rand() % (size - word.length() + 1);
                    col = rand() % (size - word.length() + 1);
                    break;
                case 'B': // Backward diagonal (top-right to bottom-left)
                    row = rand() % (size - word.length() + 1);
                    col = word.length() - 1 + rand() % (size - word.length() + 1);
                    break;
                case 'R': 
                    row = rand() % size;
                    col = word.length() - 1 + rand() % (size - word.length() + 1);
                    break;
                case 'U': // Reverse vertical
                    row = word.length() - 1 + rand() % (size - word.length() + 1);
                    col = rand() % size;
                    break;
                default:
                    return false;
            }

            if (!canPlaceWord(row, col, direction, word)) {
                continue;
            }

            for (int i = 0; i < word.length(); i++) {
                int r = row, c = col;
                switch (toupper(direction)) {
                    case 'H': c += i; break;
                    case 'V': r += i; break;
                    case 'D': r += i; c += i; break;
                    case 'B': r += i; c -= i; break;
                    case 'R': c -= i; break;
                    case 'U': r -= i; break;
                }
                grid[r][c] = toupper(word[i]);
            }
            successfullyPlacedWords.push_back(word);
            return true;
        }
        return false;
    }

    void fillEmptySpaces() {
        static const string vowels = "AAAAAEEEEIIIIIOOOOUUUY";
        static const string consonants = "BBCCCDDDDFFGGGHHJKLLLLMMNNNNPPPQRRRRSSSSTTTTVVWWXZ";
        static mt19937 rng(time(nullptr));

        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                if (grid[i][j] == ' ') {
                    if (rand() % 100 < 40) {
                        uniform_int_distribution<int> vowelDist(0, vowels.size() - 1);
                        grid[i][j] = vowels[vowelDist(rng)];
                    } else {
                        uniform_int_distribution<int> consonantDist(0, consonants.size() - 1);
                        grid[i][j] = consonants[consonantDist(rng)];
                    }
                }
            }
        }
    }

public:
    WordGrid(int n, const string &category, int diff) 
        : size(n), currentCategory(category), difficulty(diff) {
        grid.resize(n, vector<char>(n, ' '));
        categoryWordList = categoryWords[category];
        
        vector<string> wordsToPlace;
        for (const string &word : categoryWordList) {
            if (word.length() <= static_cast<size_t>(size)) {
                wordsToPlace.push_back(word);
            }
        }

        if (wordsToPlace.empty()) {
            throw runtime_error("No words in this category can fit in the grid!");
        }

        shuffle(wordsToPlace.begin(), wordsToPlace.end(), mt19937(time(nullptr)));

        vector<string> specialWords;
        int specialCount = min(2, (int)wordsToPlace.size());
        for (int i = 0; i < specialCount; i++) {
            specialWords.push_back(wordsToPlace.back());
            wordsToPlace.pop_back();
        }

        for (const string &word : specialWords) {
            bool placed = false;
            if (difficulty == 1) {
                placed = tryPlaceDirection(word, 'V'); 
            } 
            else if (difficulty == 2) {
                placed = tryPlaceDirection(word, 'D'); 
            }
            else if (difficulty == 3) {
                vector<char> hardDirs = {'R', 'U', 'B'};
                shuffle(hardDirs.begin(), hardDirs.end(), mt19937(time(nullptr)));
                for (char dir : hardDirs) {
                    placed = tryPlaceDirection(word, dir);
                    if (placed) break;
                }
            }
            if (!placed) tryPlaceDirection(word, 'H'); 
        }

        vector<char> directions;
        if (difficulty == 1) {
            directions = {'H', 'V'};
        } 
        else if (difficulty == 2) {
            directions = {'H', 'V', 'D'};
        }
        else if (difficulty == 3) {
            directions = {'H', 'V', 'D', 'R', 'U', 'B'};
        }

        for (const string &word : wordsToPlace) {
            shuffle(directions.begin(), directions.end(), mt19937(time(nullptr)));
            bool placed = false;
            for (char dir : directions) {
                placed = tryPlaceDirection(word, dir);
                if (placed) break;
            }
            if (!placed) tryPlaceDirection(word, 'H'); 
        }

        fillEmptySpaces();
    }

    void display() const {
        cout << "\n  ";
        for (int i = 0; i < size; ++i) {
            cout << " " << i;
        }
        cout << "\n";

        for (int i = 0; i < size; ++i) {
            cout << i << " ";
            for (int j = 0; j < size; ++j) {
                cout << " " << grid[i][j];
            }
            cout << "\n";
        }
    }

    bool isValidPosition(int row, int col, char direction, int length) const {
        if (row < 0 || col < 0 || row >= size || col >= size)
            return false;

        switch (toupper(direction)) {
        case 'H': 
            return (col + length) <= size;
        case 'V': 
            return (row + length) <= size;
        case 'D': 
            return (row + length) <= size && (col + length) <= size;
        case 'R': 
            return (col - length + 1) >= 0;
        case 'U': 
            return (row - length + 1) >= 0;
        case 'B':
            return (row + length) <= size && (col - length + 1) >= 0;
        default:
            return false;
        }
    }

    bool checkWordAtPosition(int row, int col, char direction, const string &word) {
        if (!isValidPosition(row, col, direction, word.length())) {
            return false;
        }

        return kmpSearch(row, col, direction, word);
    }

    bool isCategoryWord(const string &word) const {
        string upperWord = word;
        transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);
        return find(categoryWordList.begin(), categoryWordList.end(), upperWord) != categoryWordList.end();
    }

    bool isPlacedWord(const string &word) const {
        string upperWord = word;
        transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);
        return find(successfullyPlacedWords.begin(), successfullyPlacedWords.end(), upperWord) != successfullyPlacedWords.end();
    }

    bool markWordFound(const string &word) {
        string upperWord = word;
        transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);

        if (foundWords.count(upperWord)) {
            return false;
        }

        foundWords.insert(upperWord);
        return true;
    }

    int getFoundCount() const {
        return foundWords.size();
    }

    int getTotalCategoryWords() const {
        return successfullyPlacedWords.size();
    }

    string getCurrentCategory() const {
        return currentCategory;
    }

    void showRemainingCategoryWords() const {
        cout << "\nCategory words to find (" << currentCategory << "):\n";
        for (const string &word : successfullyPlacedWords) {
            string upperWord = word;
            transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);
            if (!foundWords.count(upperWord)) {
                cout << word << " ";
            }
        }
        cout << "\n";
    }
};

class WordQuestGame {
private:
    int difficulty;
    int gridSize;
    WordGrid grid;
    int score;
    string playerName;

    int calculateWordScore(const string &word) const {
        int baseScore = word.length() * 10;
        baseScore += difficulty * 5;
        baseScore += gridSize * 2;
        return baseScore;
    }

    void displayHelp() const {
        cout << "\nGame Instructions:\n";
        cout << "Enter moves in format: row col direction word\n";
        cout << "Directions:\n";
        cout << "  H (horizontal left-right)\n";
        cout << "  V (vertical top-bottom)\n";
        cout << "  D (diagonal top-left to bottom-right)\n";
        cout << "  R (reverse horizontal right-left)\n";
        cout << "  U (reverse vertical bottom-top)\n";
        cout << "  B (backward diagonal top-right to bottom-left)\n";
        cout << "Commands: quit, score, remaining, help\n";
    }

public:
    WordQuestGame(int diff, int size, const string &name, const string &category)
        : difficulty(diff), gridSize(size), grid(size, category, diff), score(0), playerName(name) {}

    void play() {
        cout << "\n=== WORD QUEST GAME ===\n";
        cout << "Player: " << playerName << "\n";
        cout << "Category: " << grid.getCurrentCategory() << "\n";
        cout << "Difficulty: " << getDifficultyName() << "\n";
        cout << "Grid Size: " << gridSize << "x" << gridSize << "\n";
        cout << "Find all " << grid.getTotalCategoryWords() << " category words to win!\n";
        displayHelp();

        grid.display();

        string input;
        while (grid.getFoundCount() < grid.getTotalCategoryWords()) {
            cout << "\nCategory words found: " << grid.getFoundCount() << "/" << grid.getTotalCategoryWords() << "\n";
            cout << "Current score: " << score << "\n";
            cout << "Enter your move (or command): ";

            string line;
            getline(cin, line);
            if (line.empty()) {
                getline(cin, line);
            }

            if (line == "quit") {
                cout << "\nYou quit early!\n";
                cout << "Final score: " << score << "\n";
                grid.showRemainingCategoryWords();
                updateScoreboard();
                return;
            }
            else if (line == "score") {
                cout << "Current score: " << score << "\n";
                continue;
            }
            else if (line == "remaining") {
                grid.showRemainingCategoryWords();
                continue;
            }
            else if (line == "help") {
                displayHelp();
                continue;
            }

            istringstream iss(line);
            int row, col;
            char direction;
            string word;

            if (!(iss >> row >> col >> direction >> word)) {
                cout << "Invalid input format! Use: row col direction word\n";
                continue;
            }

            direction = toupper(direction);
            if (direction != 'H' && direction != 'V' && direction != 'D' && 
                direction != 'R' && direction != 'U' && direction != 'B') {
                cout << "Invalid direction! Use H, V, D, R, U, or B.\n";
                continue;
            }

            if (!grid.isCategoryWord(word)) {
                cout << word << " is not in the category. Try again!\n";
                continue;
            }

            if (!grid.isPlacedWord(word)) {
                cout << word << " is not placed in this grid. Try another word!\n";
                continue;
            }

            if (!grid.checkWordAtPosition(row, col, direction, word)) {
                cout << word << " not found at specified location. Try again!\n";
                continue;
            }

            if (!grid.markWordFound(word)) {
                cout << "You already found " << word << "!\n";
                continue;
            }

            int wordScore = calculateWordScore(word);
            score += wordScore;

            cout << "Found " << word << " at (" << row << "," << col << ") ";
            switch (direction) {
            case 'H':
                cout << "horizontally";
                break;
            case 'V':
                cout << "vertically";
                break;
            case 'D':
                cout << "diagonally";
                break;
            case 'R':
                cout << "reverse horizontally";
                break;
            case 'U':
                cout << "reverse vertically";
                break;
            case 'B':
                cout << "backward diagonally";
                break;
            }
            cout << "! +" << wordScore << " points\n";
        }

        cout << "\nCongratulations! You found all " << grid.getTotalCategoryWords() << " category words!\n";
        cout << "Final score: " << score << "\n";
        updateScoreboard();
        cout << "=== GAME OVER ===\n";
    }

    void updateScoreboard() {
        if (scoreboard.find(playerName) == scoreboard.end() || score > scoreboard[playerName]) {
            scoreboard[playerName] = score;
            saveScoreboard();
        }
    }

    static void showScoreboard() {
        cout << "\n=== TOP SCORES ===\n";
        if (scoreboard.empty()) {
            cout << "No scores yet!\n";
            return;
        }

        vector<pair<string, int>> scores(scoreboard.begin(), scoreboard.end());
        sort(scores.begin(), scores.end(),
             [](const pair<string, int> &a, const pair<string, int> &b) {
                 return a.second > b.second;
             });

        int count = 0;
        for (const auto &entry : scores) {
            if (++count > 10)
                break;
            cout << count << ". " << entry.first << ": " << entry.second << "\n";
        }
    }

    string getDifficultyName() const {
        switch (difficulty) {
        case 1:
            return "Easy (horizontal/vertical)";
        case 2:
            return "Medium (+ diagonal)";
        case 3:
            return "Hard (+ reverse directions)";
        default:
            return "Unknown";
        }
    }
};

void displayMenu1() {
    cout << "\n=== WORD QUEST ===\n";
    cout << "1. New Game\n";
    cout << "2. View Scoreboard\n";
    cout << "3. Exit\n";
    cout << "Choose option: ";
}

int getDifficulty() {
    int diff;
    cout << "\nSelect difficulty:\n";
    cout << "1. Easy (horizontal/vertical)\n";
    cout << "2. Medium (+ diagonal)\n";
    cout << "3. Hard (+ reverse directions)\n";
    cout << "Choose difficulty (1-3): ";
    cin >> diff;

    while (diff < 1 || diff > 3) {
        cout << "Invalid choice. Please enter 1-3: ";
        cin >> diff;
    }

    return diff;
}

int getGridSize() {
    int size;
    cout << "\nSelect grid size:\n";
    cout << "1. 5x5\n";
    cout << "2. 6x6\n";
    cout << "3. 7x7\n";
    cout << "4. 8x8\n";
    cout << "Choose size (1-4): ";
    cin >> size;

    while (size < 1 || size > 4) {
        cout << "Invalid choice. Please enter 1-4: ";
        cin >> size;
    }

    return size + 4;
}

string getPlayerName() {
    string name;
    cout << "\nEnter your name: ";
    cin >> name;
    return name;
}

string selectCategory() {
    int choice;
    cout << "\nSelect a category:\n";
    int i = 1;
    vector<string> categories;
    for (const auto &pair : categoryWords) {
        cout << i << ". " << pair.first << "\n";
        categories.push_back(pair.first);
        i++;
    }
    cout << "Choose category (1-" << categories.size() << "): ";
    cin >> choice;

    while (choice < 1 || choice > categories.size()) {
        cout << "Invalid choice. Please enter 1-" << categories.size() << ": ";
        cin >> choice;
    }

    return categories[choice - 1];
}

void playwordquest()
{
    srand(time(nullptr));
    loadScoreboard();

    int choice;
    do {
        displayMenu1();
        cin >> choice;
        cin.ignore(); 

        switch (choice) {
        case 1: {
            string name = getPlayerName();
            int diff = getDifficulty();
            int size = getGridSize();
            string category = selectCategory();
            WordQuestGame game(diff, size, name, category);
            game.play();
            break;
        }
        case 2:
            WordQuestGame::showScoreboard();
            break;
        case 3:
            cout << "Thanks for playing Word Quest!\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } 
    while (choice != 3);

    return;
}


class SudokuGame {
    private:
        int board[9][9];
        int solution[9][9];
        int initialBoard[9][9]; 
        int difficulty;
        int mistakes;
        int hintsUsed;
        time_point<system_clock> startTime;
        bool timerRunning;
    
        bool isSafe(int row, int col, int num) {
            for (int x = 0; x < 9; x++)
                if (board[row][x] == num)
                    return false;
    
            for (int x = 0; x < 9; x++)
                if (board[x][col] == num)
                    return false;
    
            int boxRowStart = row - row % 3;
            int boxColStart = col - col % 3;
    
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    if (board[i + boxRowStart][j + boxColStart] == num)
                        return false;
    
            return true;
        }
    
        bool solveSudoku(int row, int col) {
            if (row == 8 && col == 9)
                return true;
    
            if (col == 9) {
                row++;
                col = 0;
            }
    
            if (board[row][col] > 0)
                return solveSudoku(row, col + 1);
    
            for (int num = 1; num <= 9; num++) {
                if (isSafe(row, col, num)) {
                    board[row][col] = num;
    
                    if (solveSudoku(row, col + 1))
                        return true;
                }
    
                board[row][col] = 0;
            }
            return false;
        }
    
        bool generateSudoku(int row, int col) {
            if (row == 8 && col == 9)
                return true;
    
            if (col == 9) {
                row++;
                col = 0;
            }
    
            vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
            shuffle(nums.begin(), nums.end(), mt19937(random_device()()));
    
            for (int num : nums) {
                if (isSafe(row, col, num)) {
                    board[row][col] = num;
    
                    if (generateSudoku(row, col + 1))
                        return true;
    
                    board[row][col] = 0;
                }
            }
            return false;
        }
    
        void removeNumbers() {
            int cellsToRemove;
            switch (difficulty) {
                case 1: cellsToRemove = 40; break; // Easy
                case 2: cellsToRemove = 50; break; // Medium
                case 3: cellsToRemove = 60; break; // Hard
                default: cellsToRemove = 40;
            }
    
            for (int i = 0; i < 9; i++) {
                for (int j = 0; j < 9; j++) {
                    solution[i][j] = board[i][j];
                    initialBoard[i][j] = board[i][j];
                }
            }
    
            int attempts = 0;
            while (cellsToRemove > 0 && attempts < 200) {
                int row = rand() % 9;
                int col = rand() % 9;
    
                if (board[row][col] != 0) {
                    int temp = board[row][col];
                    board[row][col] = 0;
    
                    int tempBoard[9][9];
                    copy(&board[0][0], &board[0][0] + 81, &tempBoard[0][0]);
                    
                    if (countSolutions(0, 0) == 1) {
                        initialBoard[row][col] = 0; // Mark as editable
                        cellsToRemove--;
                    } else {
                        board[row][col] = temp;
                    }
                }
                attempts++;
            }
        }
    
        int countSolutions(int row, int col) {
            if (row == 8 && col == 9)
                return 1;
    
            if (col == 9) {
                row++;
                col = 0;
            }
    
            if (board[row][col] != 0)
                return countSolutions(row, col + 1);
    
            int total = 0;
            for (int num = 1; num <= 9 && total < 2; num++) {
                if (isSafe(row, col, num)) {
                    board[row][col] = num;
                    total += countSolutions(row, col + 1);
                    board[row][col] = 0;
                }
            }
            return total;
        }
    
        void startTimer() {
            startTime = system_clock::now();
            timerRunning = true;
        }
    
        int getElapsedTime() {
            if (!timerRunning) return 0;
            auto now = system_clock::now();
            return duration_cast<seconds>(now - startTime).count();
        }
    
        void displayTime(int seconds) {
            int minutes = seconds / 60;
            seconds %= 60;
            cout << "Time: ";
            if (minutes < 10) cout << "0";
            cout << minutes << ":";
            if (seconds < 10) cout << "0";
            cout << seconds;
        }
    
    public:
        SudokuGame(int diff) : difficulty(diff), mistakes(0), hintsUsed(0), timerRunning(false) {
            srand(time(0));
            initializeBoard();
        }
    
        void initializeBoard() {
            for (int i = 0; i < 9; i++)
                for (int j = 0; j < 9; j++)
                    board[i][j] = 0;
    
            generateSudoku(0, 0);
    
            removeNumbers();
            
            startTimer();
        }
    
        void printBoard() {
            cout << "\n";
            for (int i = 0; i < 9; i++) {
                if (i % 3 == 0 && i != 0) {
                    cout << "------+-------+------\n";
                }
                for (int j = 0; j < 9; j++) {
                    if (j % 3 == 0 && j != 0) {
                        cout << "| ";
                    }
                    if (board[i][j] == 0) {
                        cout << ". ";
                    } else {
                        cout << board[i][j] << " ";
                    }
                }
                cout << "\n";
            }
            cout << "\nTime: " << getElapsedTime() << "s | Mistakes: " << mistakes 
                 << " | Hints: " << hintsUsed << "\n";
        }
        
        void printSolution() {
            cout << "\nSolution:\n";
            for (int i = 0; i < 9; i++) {
                if (i % 3 == 0 && i != 0) {
                    cout << "------+-------+------\n";
                }
                for (int j = 0; j < 9; j++) {
                    if (j % 3 == 0 && j != 0) {
                        cout << "| ";
                    }
                    cout << solution[i][j] << " ";
                }
                cout << "\n";
            }
        }
    
        bool isSolved() {
            for (int i = 0; i < 9; i++)
                for (int j = 0; j < 9; j++)
                    if (board[i][j] != solution[i][j])
                        return false;
            return true;
        }
    
        bool makeMove(int row, int col, int num) {
            if (row < 0 || row >= 9 || col < 0 || col >= 9 || num < 1 || num > 9)
                return false;
    
            if (initialBoard[row][col] == 0) {
                if (num == solution[row][col]) {
                    board[row][col] = num;
                    return true;
                } else {
                    mistakes++;
                    return false;
                }
            }
            return false;
        }
    
        bool giveHint() {
            for (int i = 0; i < 9; i++) {
                for (int j = 0; j < 9; j++) {
                    if (board[i][j] == 0 && initialBoard[i][j] == 0) {
                        board[i][j] = solution[i][j];
                        hintsUsed++;
                        return true;
                    }
                }
            }
            return false;
        }
    
        void solve() {
            solveSudoku(0, 0);
            timerRunning = false;
        }
    
        int calculateScore() {
            int timeScore = max(0, 1000 - getElapsedTime() * 2);
            int difficultyMultiplier = difficulty * 2;
            int mistakePenalty = mistakes * 50;
            int hintPenalty = hintsUsed * 100;
            
            return max(0, (timeScore * difficultyMultiplier) - mistakePenalty - hintPenalty);
        }
    };
    
    void clearInputBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    void displayMenu() {
        cout << "\n=== SUDOKU GAME ===\n";
        cout << "1. New Game\n";
        cout << "2. How to Play\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
    }
    
    void displayGameMenu() {
        cout << "\nGAME MENU:\n";
        cout << "1. Make a move\n";
        cout << "2. Get a hint\n";
        cout << "3. Check solution\n";
        cout << "4. Solve puzzle\n";
        cout << "5. New game\n";
        cout << "6. Main menu\n";
        cout << "Enter your choice: ";
    }
    
    void displayDifficultyMenu() {
        cout << "\nSelect difficulty:\n";
        cout << "1. Easy\n";
        cout << "2. Medium\n";
        cout << "3. Hard\n";
        cout << "Enter your choice: ";
    }
    
    void displayInstructions() {
        cout << "\nHOW TO PLAY SUDOKU:\n";
        cout << "1. Fill the grid so that every row, column, and 3x3 box\n";
        cout << "   contains the numbers 1-9 without repeating.\n";
        cout << "2. You can only enter numbers in empty cells (marked with '.')\n";
        cout << "3. Each wrong attempt will count as a mistake\n";
        cout << "4. You can ask for hints, but they will reduce your final score\n";
        cout << "5. Try to complete the puzzle with fewest mistakes and fastest time!\n\n";
        cout << "Press Enter to continue...";
        clearInputBuffer();
        cin.get();
    }
    
    void playsudoku() 
    {
        cout << "Welcome to Sudoku Challenge!\n";
        
        int choice;
        SudokuGame* game = nullptr;
    
        while (true) {
            displayMenu();
            
            if (!(cin >> choice)) {
                cout << "Invalid input. Please enter a number.\n";
                clearInputBuffer();
                continue;
            }
    
            if (choice == 1) {
                int diff;
                displayDifficultyMenu();
                if (!(cin >> diff)) {
                    cout << "Invalid input. Please enter a number.\n";
                    clearInputBuffer();
                    continue;
                }
    
                if (diff < 1 || diff > 3) {
                    cout << "Invalid difficulty. Defaulting to Easy.\n";
                    diff = 1;
                }
    
                if (game != nullptr) delete game;
                game = new SudokuGame(diff);
    
                while (true) {
                    game->printBoard();
                    displayGameMenu();
    
                    int option;
                    if (!(cin >> option)) {
                        cout << "Invalid input. Please enter a number.\n";
                        clearInputBuffer();
                        continue;
                    }
    
                    if (option == 1) {
                        int row, col, num;
                        cout << "Enter row (1-9), column (1-9), and number (1-9): ";
                        if (!(cin >> row >> col >> num)) {
                            cout << "Invalid input. Please enter numbers only.\n";
                            clearInputBuffer();
                            continue;
                        }
    
                        if (game->makeMove(row-1, col-1, num)) {
                            cout << "Correct move!\n";
                            if (game->isSolved()) {
                                cout << "\nCONGRATULATIONS! You solved the puzzle!\n";
                                game->printBoard();
                                cout << "\nYour score: " << game->calculateScore() << "\n";
                                break;
                            }
                        } else {
                            cout << "Incorrect move or invalid position. Try again.\n";
                        }
                    } 
                    else if (option == 2) {
                        if (game->giveHint()) {
                            cout << "Hint applied!\n";
                            if (game->isSolved()) {
                                cout << "\nPuzzle completed with hints!\n";
                                game->printBoard();
                                cout << "\nYour score: " << game->calculateScore() << "\n";
                                break;
                            }
                        } else {
                            cout << "No empty cells left for hints.\n";
                        }
                    }
                    else if (option == 3) {
                        game->printSolution();
                        cout << "\nPress Enter to continue...";
                        clearInputBuffer();
                        cin.get();
                    }
                    else if (option == 4) {
                        game->solve();
                        cout << "\nPuzzle solved automatically:\n";
                        game->printBoard();
                        cout << "\nYour score: " << game->calculateScore() << "\n";
                        break;
                    }
                    else if (option == 5) {
                        break;
                    }
                    else if (option == 6) {
                        delete game;
                        game = nullptr;
                        break;
                    }
                    else {
                        cout << "Invalid option. Try again.\n";
                    }
                }
            }
            else if (choice == 2) {
                displayInstructions();
            }
            else if (choice == 3) {
                if (game != nullptr) delete game;
                cout << "Thanks for playing Sudoku Challenge!\n";
                break;
            }
            else {
                cout << "Invalid choice. Try again.\n";
            }
        }
    
        return;
    }


enum class Color { DEFAULT, RED, GREEN, YELLOW, BLUE, WHITE };

struct Treasure {
    int x, y;
    int value;
    bool collected;
};

class PirateTreasureGame {
private:
    int gridSize;
    pair<int, int> playerPos;
    vector<Treasure> treasures;
    int score;
    vector<pair<int, int>> greedyPath;
    int movesLeft;

    void setColor(Color color) {
    #ifdef _WIN32
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        int colorCode;
        switch (color) {
        case Color::RED: colorCode = 12; break;
        case Color::GREEN: colorCode = 10; break;
        case Color::YELLOW: colorCode = 14; break;
        case Color::BLUE: colorCode = 9; break;
        case Color::WHITE: colorCode = 15; break;
        default: colorCode = 7; break;
        }
        SetConsoleTextAttribute(hConsole, colorCode);
    #else
        string colorCode;
        switch (color) {
        case Color::RED: colorCode = "\033[31m"; break;
        case Color::GREEN: colorCode = "\033[32m"; break;
        case Color::YELLOW: colorCode = "\033[33m"; break;
        case Color::BLUE: colorCode = "\033[34m"; break;
        case Color::WHITE: colorCode = "\033[37m"; break;
        default: colorCode = "\033[0m"; break;
        }
        cout << colorCode;
    #endif
    }

    void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
    }

    int calculateDistance(int x1, int y1, int x2, int y2) {
        return abs(x2 - x1) + abs(y2 - y1);
    }

public:
    PirateTreasureGame(int size = 8, int moveCount = 30, int treasureCount = 10)
        : gridSize(size), score(0), movesLeft(moveCount) {
        playerPos = {0, 0};
        generateTreasures(treasureCount);
    }

    void generateTreasures(int count) {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> posDist(0, gridSize - 1);
        uniform_int_distribution<int> valueDist(10, 100);

        treasures.clear();
        while (treasures.size() < count) {
            Treasure t;
            t.x = posDist(gen);
            t.y = posDist(gen);
            t.value = valueDist(gen);
            t.collected = false;

            bool exists = any_of(treasures.begin(), treasures.end(),
                [&](const Treasure& other) { return t.x == other.x && t.y == other.y; });
            if (!exists && !(t.x == 0 && t.y == 0)) treasures.push_back(t);
        }
    }

    void printWelcomeScreen() {
        setColor(Color::YELLOW);
        cout << "=== Pirate's Greed ===\n";
        setColor(Color::WHITE);
        cout << "Welcome to Pirate's Greed!\n";
        cout << "- WASD: Move\n";
        cout << "- $: Treasure with value shown\n";
        cout << "- P: You (Pirate)\n";
        cout << "- G: Show greedy path\n";
        cout << "- Q: Quit\n\n";
        pauseScreen();
    }

    void pauseScreen() {
        cout << "Press Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

    void calculateGreedyPath() {
    greedyPath.clear();

    vector<Treasure> remaining;
    for (const auto& t : treasures) {
        if (!t.collected) {
            remaining.push_back(t);
        }
    }

    sort(remaining.begin(), remaining.end(), [this](const Treasure& a, const Treasure& b) {
        int distanceA = calculateDistance(playerPos.first, playerPos.second, a.x, a.y);
        int distanceB = calculateDistance(playerPos.first, playerPos.second, b.x, b.y);
        double ratioA = static_cast<double>(a.value) / distanceA;
        double ratioB = static_cast<double>(b.value) / distanceB;
        return ratioA > ratioB;
    });

    for (const auto& t : remaining) {
        greedyPath.push_back({t.x, t.y});
    }
}

    void movePlayer(char direction) {
        if (movesLeft <= 0) return;
        int dx = 0, dy = 0;
        switch (toupper(direction)) {
        case 'W': dy = -1; break;
        case 'S': dy = 1; break;
        case 'A': dx = -1; break;
        case 'D': dx = 1; break;
        default: return;
        }

        int newX = playerPos.first + dx;
        int newY = playerPos.second + dy;

        if (newX >= 0 && newX < gridSize && newY >= 0 && newY < gridSize) {
            playerPos = {newX, newY};
            movesLeft--;
            checkTreasureCollection();
        } else {
            cout << "Cannot move outside the grid!\n";
        }
    }

    void checkTreasureCollection() {
        bool collectedAny = false;
        for (auto& t : treasures) {
            if (!t.collected && t.x == playerPos.first && t.y == playerPos.second) {
                score += t.value;
                t.collected = true;
                cout << "Collected treasure worth " << t.value << "!\n";
                collectedAny = true;
            }
        }
        if (collectedAny) {
            calculateGreedyPath();
        }
    }

    void display() {
        clearScreen();
        setColor(Color::YELLOW);
        cout << "=== Pirate's Greed ===\n";
        setColor(Color::WHITE);
        cout << "Score: "; setColor(Color::GREEN); cout << score;
        setColor(Color::WHITE);
        cout << " | Moves Left: "; setColor(Color::RED); cout << movesLeft << "\n\n";
        setColor(Color::WHITE);

        cout << "    ";
        for (int x = 0; x < gridSize; x++) {
            cout << "    " << x;
        }
        cout << "\n";

        for (int y = 0; y < gridSize; ++y) {
            cout << "    ";
            for (int i = 0; i < gridSize; ++i) cout << "+----";
            cout << "+\n";

            cout << setw(3) << y << " ";

            for (int x = 0; x < gridSize; ++x) {
                cout << "|";
                if (playerPos.first == x && playerPos.second == y) {
                    setColor(Color::BLUE); cout << setw(4) << " P"; setColor(Color::WHITE);
                } else {
                    bool found = false;
                    for (const auto& t : treasures) {
                        if (!t.collected && t.x == x && t.y == y) {
                            setColor(Color::YELLOW);
                            string val = "$" + to_string(t.value);
                            cout << setw(4) << val;
                            setColor(Color::WHITE);
                            found = true;
                            break;
                        }
                    }
                    if (!found) cout << setw(4) << " ";
                }
            }
            cout << "|\n";
        }

        cout << "    ";
        for (int i = 0; i < gridSize; ++i) cout << "+----";
        cout << "+\n";

        if (!greedyPath.empty()) {
            cout << "\nGreedy Path: ";
            setColor(Color::GREEN);
            for (const auto& p : greedyPath)
                cout << "(" << p.first << "," << p.second << ") ";
            setColor(Color::WHITE);
            cout << "\n";
        }
    }

    void runGame() {
        printWelcomeScreen();
        string input;
        char choice;

        while (true) {
            display();
            if (movesLeft <= 0) {
                cout << "\nNo moves left! Game over.\n";
                cout << "Final Score: " << score << "\n";
                pauseScreen();
                return;
            }
            cout << "\n[WASD: Move] [G: Greedy Path] [Q: Quit] > ";
            getline(cin, input);
            if (input.empty()) continue;
            choice = toupper(input[0]);

            switch (choice) {
                case 'W': case 'A': case 'S': case 'D': movePlayer(choice); break;
                case 'G': calculateGreedyPath(); break;
                case 'Q': cout << "Thanks for playing!\n"; return;
                default: cout << "Invalid command!\n"; pauseScreen();
            }
        }
    }
    
};
    void pirate_runGame() {
        cout << "Select difficulty:\n";
        cout << "1. Easy (30 moves)\n";
        cout << "2. Medium (20 moves)\n";
        cout << "3. Hard (15 moves, more treasures)\n";
        cout << "Enter choice: ";
        int choice;
        cin >> choice;
        cin.ignore();

        int moves = 30, treasureCount = 10;
        if (choice == 2) {
            moves = 20;
        } else if (choice == 3) {
            moves = 15;
            treasureCount = 15;
        }

        PirateTreasureGame game(8, moves, treasureCount);
        game.runGame();
    }


void printLine(int length, char ch = '=') {
    for (int i = 0; i < length; ++i)
        cout << ch;
    cout << endl;
}

int main() {
    int choice;

    cout << endl;
    cout << endl;

    while (true) {
        printLine(55);
        cout << "   ____    _    __  __ _____ ____  _     _____   __ __  \n";
        cout << "  / ___|  / \\  |  \\/  | ____|  _ \\| |   | ____| \\ \\/ /  \n";
        cout << " | |  _  / _ \\ | |\\/| |  _| | |_) | |   |  _|    \\  /   \n";
        cout << " | |_| |/ ___ \\| |  | | |___|  __/| |___| |___   /  \\   \n";
        cout << "  \\____/_/   \\_\\_|  |_|_____|_|   |_____|_____| /_/\\_\\  \n";
        cout << "                                              \n";
        printLine(55);

        cout << "\nSelect a game to play:\n";
        cout << "+-----------------------------+\n";
        cout << "| 1. Play Coin Collector      |\n";
        cout << "| 2. Play Word Quest          |\n";
        cout << "| 3. Play Sudoku              |\n";
        cout << "| 4. Play Pirate Hunt         |\n";
        cout << "| 5. Exit                     |\n";
        cout << "+-----------------------------+\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        cout << endl;

        switch (choice) {
            case 1:
                cout << "[Launching Coin Collector...]\n";
                playcoincollector();
                break;
            case 2:
                cout << "[Launching Word Quest...]\n";
                playwordquest();
                break;
            case 3:
                cout << "[Launching Sudoku...]\n";
                playsudoku();
                break;
            case 4:
                cout << "[Launching Pirate Hunt...]\n";
                pirate_runGame();
                break;
            case 5:
                cout << "Thank you for playing at GAMEPLEX. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice. Please enter a number between 1 and 5.\n";
        }

        cout << "\n";
    }

    return 0;
}