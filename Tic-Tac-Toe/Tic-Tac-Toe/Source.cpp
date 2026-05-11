#include <iostream>
#include <array>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

constexpr int BOARD_SIZE = 3;
constexpr int TOTAL_CELLS = BOARD_SIZE * BOARD_SIZE;

constexpr char PLAYER_X = 'X';
constexpr char PLAYER_O = 'O';
constexpr char EMPTY = ' ';

namespace Color {
    constexpr const char* RESET = "\033[0m";
    constexpr const char* BOLD = "\033[1m";
    constexpr const char* RED = "\033[31m";
    constexpr const char* CYAN = "\033[36m";
    constexpr const char* YELLOW = "\033[33m";
    constexpr const char* GREEN = "\033[32m";
    constexpr const char* MAGENTA = "\033[35m";
}

using Board = array<char, TOTAL_CELLS>;

void  initBoard(Board& board);
void  displayBoard(const Board& board);
bool  makeMove(Board& board, int cell, char symbol);
bool  checkWin(const Board& board, char symbol);
bool  checkDraw(const Board& board);
int   getInput(const string& prompt, int lo, int hi);
char  switchPlayer(char current);
void  printBanner();
void  printResult(char winner);

int main()
{
    printBanner();

    bool playAgain = true;

    while (playAgain)
    {
        Board board;
        initBoard(board);

        char currentPlayer = PLAYER_X;
        int  moveCount = 0;
        bool gameOver = false;

        cout << Color::YELLOW << Color::BOLD
            << "\n  Player X — enter a cell number (1-9) to place your mark.\n"
            << "  Player O does the same. Good luck!\n"
            << Color::RESET;

        while (!gameOver)
        {
            displayBoard(board);

            cout << Color::BOLD
                << "\n  Player " << currentPlayer << "'s turn.\n"
                << Color::RESET;

            int cell = getInput("  Choose a cell (1-9): ", 1, 9);
            int idx = cell - 1;

            if (!makeMove(board, idx, currentPlayer))
            {
                cout << Color::RED
                    << "  ✗  Cell " << cell << " is already taken. Try again.\n"
                    << Color::RESET;
                continue;
            }

            ++moveCount;

            if (checkWin(board, currentPlayer))
            {
                displayBoard(board);
                printResult(currentPlayer);
                gameOver = true;
            }
            else if (checkDraw(board))
            {
                displayBoard(board);
                printResult(EMPTY);
                gameOver = true;
            }
            else
            {
                currentPlayer = switchPlayer(currentPlayer);
            }
        }

        char answer = ' ';
        cout << Color::CYAN << "\n  Play again? (y / n): " << Color::RESET;
        cin >> answer;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        playAgain = (tolower(static_cast<unsigned char>(answer)) == 'y');
    }

    cout << Color::MAGENTA << Color::BOLD
        << "\n  Thanks for playing! Goodbye.\n\n"
        << Color::RESET;

    return 0;
}

void initBoard(Board& board)
{
    board.fill(EMPTY);
}

void displayBoard(const Board& board)
{
    cout << '\n';

    auto cellColor = [](char c) -> const char* {
        if (c == PLAYER_X) return Color::CYAN;
        if (c == PLAYER_O) return Color::RED;
        return Color::RESET;
        };

    for (int row = 0; row < BOARD_SIZE; ++row)
    {
        cout << "  ";
        for (int col = 0; col < BOARD_SIZE; ++col)
        {
            int  idx = row * BOARD_SIZE + col;
            char c = board[idx];

            if (c == EMPTY)
                cout << Color::YELLOW << (idx + 1) << Color::RESET;
            else
                cout << cellColor(c) << Color::BOLD << c << Color::RESET;

            if (col < BOARD_SIZE - 1)
                cout << " | ";
        }
        cout << '\n';

        if (row < BOARD_SIZE - 1)
            cout << "  ---+---+---\n";
    }
    cout << '\n';
}

bool makeMove(Board& board, int idx, char symbol)
{
    if (board[idx] != EMPTY)
        return false;

    board[idx] = symbol;
    return true;
}

bool checkWin(const Board& board, char symbol)
{
    constexpr array<array<int, 3>, 8> LINES = { {
        {0, 1, 2},
        {3, 4, 5},
        {6, 7, 8},
        {0, 3, 6},
        {1, 4, 7},
        {2, 5, 8},
        {0, 4, 8},
        {2, 4, 6}
    } };

    for (const auto& line : LINES)
    {
        if (board[line[0]] == symbol &&
            board[line[1]] == symbol &&
            board[line[2]] == symbol)
            return true;
    }
    return false;
}

bool checkDraw(const Board& board)
{
    for (char c : board)
        if (c == EMPTY)
            return false;
    return true;
}

int getInput(const string& prompt, int lo, int hi)
{
    int value = 0;
    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail() || value < lo || value > hi)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << Color::RED
                << "  ✗  Invalid input. Please enter a number between "
                << lo << " and " << hi << ".\n"
                << Color::RESET;
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

char switchPlayer(char current)
{
    return (current == PLAYER_X) ? PLAYER_O : PLAYER_X;
}

void printBanner()
{
    cout << Color::MAGENTA << Color::BOLD
        << "\n"
        << "  ╔══════════════════════════════════╗\n"
        << "  ║           TIC-TAC-TOE            ║\n"
        << "  ║                                  ║\n"
        << "  ╚══════════════════════════════════╝\n"
        << Color::RESET;
}

void printResult(char winner)
{
    if (winner == EMPTY)
    {
        cout << Color::YELLOW << Color::BOLD
            << "  ══════════  IT'S A DRAW!  ══════════\n"
            << Color::RESET;
    }
    else
    {
        cout << Color::GREEN << Color::BOLD
            << "  ══════  PLAYER " << winner << " WINS!  🎉  ══════\n"
            << Color::RESET;
    }
}