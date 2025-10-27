#include <iostream>
#include <vector>
#include <cmath> // For abs()
#include <string> 

using namespace std;

// --- Using global variables is easier to cram than classes ---
int N;
vector<int> board; // board[row] = col
int solution_count = 0;

void print_board() {
    solution_count++;
    cout << "\n--- Solution " << solution_count << " ---" << endl;
    for (int row = 0; row < N; ++row) {
        for (int col = 0; col < N; ++col) {
            if (board[row] == col) {
                cout << "Q ";
            } else {
                cout << ". ";
            }
        }
        cout << endl;
    }
}

bool is_safe(int row, int col) {
    // Check all previous rows
    for (int prev_row = 0; prev_row < row; ++prev_row) {
        int prev_col = board[prev_row];
        
        // Check column
        if (prev_col == col) {
            return false;
        }
            
        // Check diagonal
        if (abs(prev_row - row) == abs(prev_col - col)) {
            return false;
        }
    }
    return true;
}

void solve(int row) {
    // Base Case: All queens are placed
    if (row == N) {
        print_board();
        return;
    }

    // Recursive Step: Try each column in the current row
    for (int col = 0; col < N; ++col) {
        if (is_safe(row, col)) {
            // Place
            board[row] = col;
            
            // Recurse
            solve(row + 1);
            
            // Backtrack (happens implicitly)
        }
    }
}

int main() {
    cout << "Enter N [default: 4]: ";
    string input;
    getline(cin, input);
    
    N = input.empty() ? 4 : stoi(input);

    if (N <= 0) {
        cout << "N must be > 0." << endl;
        return 1;
    }

    // Resize the global board
    board.resize(N);
    
    cout << "--- Finding solutions for N=" << N << " ---" << endl;
    
    // Start solving from row 0
    solve(0);
    
    cout << "\nFound " << solution_count << " solutions." << endl;
    
    return 0;
}
