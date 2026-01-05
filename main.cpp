#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

class Game2048 {
    private:
        vector<vector<int> > grid;
        int score;
        bool gameOver;
        bool hasWon;

    public:
        Game2048() : score(0), gameOver(false) {
            grid.resize(4, vector<int>(4, 0));
            srand(time(0));

            // Start with two random tiles
            addRandomTile();
            addRandomTile();
        }

        bool canMove() {
            // Check for empty cells
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    if (grid[i][j] == 0) {
                        return true;  // Empty cell = can move
                    }
                }
            }
            
            // Check for possible merges (horizontal)
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 3; j++) {
                    if (grid[i][j] == grid[i][j + 1]) {
                        return true;  // Adjacent identical tiles
                    }
                }
            }
            
            // Check for possible merges (vertical)
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 4; j++) {
                    if (grid[i][j] == grid[i + 1][j]) {
                        return true;  // Adjacent identical tiles
                    }
                }
            }
            
            return false;  // No moves possible
        }

        bool checkWin() {
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    if (grid[i][j] == 2048) {
                        return true;
                    }
                }
            }
            return false;
        }

        void addRandomTile() {
            vector<pair<int, int> > emptyCells;
            
            // Find all empty cells
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    if (grid[i][j] == 0) {
                        emptyCells.push_back(make_pair(i, j));
                    }
                }
            }
            
            if (!emptyCells.empty()) {
                int randomIndex = rand() % emptyCells.size();
                int value = (rand() % 10 == 0) ? 4 : 2;  // 10% chance for 4, 90% for 2
                
                int row = emptyCells[randomIndex].first;
                int col = emptyCells[randomIndex].second;
                grid[row][col] = value;
            }
        }
        
        void display() {
            system("clear");
            cout << "=== 2048 GAME ===" << endl;
            cout << "Score: " << score << endl;
            
            if (hasWon && !gameOver) {
                cout << "YOU WON! Reached 2048! Continue playing for higher scores!" << endl;
            } else if (gameOver) {
                cout << "GAME OVER! No more moves possible." << endl;
            }
            
            cout << "Use WASD to move tiles" << endl << endl;
            
            for (int i = 0; i < 4; i++) {
                cout << "+------+------+------+------+" << endl;
                cout << "|";
                for (int j = 0; j < 4; j++) {
                    if (grid[i][j] == 0) {
                        cout << setw(6) << " " << "|";
                    } else {
                        cout << setw(6) << grid[i][j] << "|";
                    }
                }
                cout << endl;
            }
            cout << "+------+------+------+------+" << endl << endl;
        }
        
        // Core sliding function - slides and merges a single row/column
        vector<int> slideAndMerge(vector<int> line) {
            vector<int> result(4, 0);
            int pos = 0;
            
            // Step 1: Move all non-zero elements to the left
            for (int i = 0; i < 4; i++) {
                if (line[i] != 0) {
                    result[pos] = line[i];
                    pos++;
                }
            }
            
            // Step 2: Merge adjacent identical tiles
            for (int i = 0; i < 3; i++) {
                if (result[i] != 0 && result[i] == result[i + 1]) {
                    result[i] *= 2;        // Double the tile value
                    score += result[i];    // Add to score
                    result[i + 1] = 0;     // Remove the merged tile
                    i++;                   // Skip next position (already processed)
                }
            }
            
            // Step 3: Move elements left again after merging
            vector<int> final(4, 0);
            pos = 0;
            for (int i = 0; i < 4; i++) {
                if (result[i] != 0) {
                    final[pos] = result[i];
                    pos++;
                }
            }
            
            return final;
        }
        
        bool moveLeft() {
            bool moved = false;
            for (int i = 0; i < 4; i++) {
                vector<int> originalRow = grid[i];
                vector<int> newRow = slideAndMerge(originalRow);
                
                // Check if this row actually changed
                for (int j = 0; j < 4; j++) {
                    if (originalRow[j] != newRow[j]) {
                        moved = true;
                    }
                    grid[i][j] = newRow[j];
                }
            }
            return moved;
        }
        
        bool moveRight() {
            bool moved = false;
            for (int i = 0; i < 4; i++) {
                vector<int> row = grid[i];
                reverse(row.begin(), row.end());     // Reverse
                row = slideAndMerge(row);            // Slide left
                reverse(row.begin(), row.end());     // Reverse back
                
                // Check if changed and update
                for (int j = 0; j < 4; j++) {
                    if (grid[i][j] != row[j]) {
                        moved = true;
                    }
                    grid[i][j] = row[j];
                }
            }
            return moved;
        }
        
        bool moveUp() {
            bool moved = false;
            for (int j = 0; j < 4; j++) {
                vector<int> column(4);
                // Extract column
                for (int i = 0; i < 4; i++) {
                    column[i] = grid[i][j];
                }
                
                vector<int> newColumn = slideAndMerge(column);
                
                // Put column back and check if changed
                for (int i = 0; i < 4; i++) {
                    if (grid[i][j] != newColumn[i]) {
                        moved = true;
                    }
                    grid[i][j] = newColumn[i];
                }
            }
            return moved;
        }
        
        bool moveDown() {
            bool moved = false;
            for (int j = 0; j < 4; j++) {
                vector<int> column(4);
                // Extract column
                for (int i = 0; i < 4; i++) {
                    column[i] = grid[i][j];
                }
                
                reverse(column.begin(), column.end());   // Reverse
                column = slideAndMerge(column);          // Slide
                reverse(column.begin(), column.end());   // Reverse back
                
                // Put column back and check if changed
                for (int i = 0; i < 4; i++) {
                    if (grid[i][j] != column[i]) {
                        moved = true;
                    }
                    grid[i][j] = column[i];
                }
            }
            return moved;
        }
        
        void play() {
            char move;
            while (!gameOver) {
                display();
                
                // Check win condition (but allow continuing)
                if (!hasWon && checkWin()) {
                    hasWon = true;
                    display();  // Show win message
                    cout << "Congratulations! You reached 2048!" << endl;
                    cout << "Press 'c' to continue or 'q' to quit: ";
                    cin >> move;
                    if (move == 'q') break;
                    continue;
                }
                
                cout << "Enter move (w/a/s/d) or q to quit: ";
                cin >> move;
                
                if (move == 'q') break;
                
                bool moved = false;
                switch (move) {
                    case 'a': moved = moveLeft(); break;
                    case 'd': moved = moveRight(); break;
                    case 'w': moved = moveUp(); break;
                    case 's': moved = moveDown(); break;
                    default: 
                        cout << "Use WASD keys!" << endl; 
                        continue;
                }
                
                if (moved) {
                    addRandomTile();
                    
                    // Check if game is over after adding new tile
                    if (!canMove()) {
                        gameOver = true;
                        display();
                        cout << "Final Score: " << score << endl;
                        cout << "Thanks for playing!" << endl;
                    }
                } else {
                    cout << "Invalid move! Try a different direction." << endl;
                }
            }
        }
};

int main() {
    cout << "Welcome to 2048!" << endl;
    cout << "Combine tiles to reach 2048!" << endl;
    cout << "Press Enter to start...";
    cin.get();
    
    Game2048 game;
    game.play();
    return 0;
}