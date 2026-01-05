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

    public:
        Game2048() : score(0), gameOver(false) {
            grid.resize(4, vector<int>(4, 0));
            srand(time(0));

            // Start with two random tiles
            addRandomTile();
            addRandomTile();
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
        
        void play() {
            char move;
            while (!gameOver) {
                display();
                cout << "Enter move (w/a/s/d) or q to quit: ";
                cin >> move;
                
                if (move == 'q') break;
                
                // We'll add the movement logic next!
            }
        }
};

int main() {
    Game2048 game;
    game.play();
    return 0;
}