#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib> // rand, srand, system
#include <windows.h> // SetConsoleTextAttribute, Sleep
#include <ctime>
#include "game.h"    //PROTYPES OF FUNCTIONS
#include <conio.h> // getch
#include <fstream> // file handling
using namespace std;

// ---------- Globals & Constants  ----------
int g_playerShots;
int g_cpuShots;
int Mode_choice;
int p_Mode_choice;
string p_name1;
string p_name2;
int p_score1 = 0;
int p_score2 = 0;

int g_player1Score = 0; // Tracks score for Player 1 / User
int g_player2Score = 0; // Tracks score for CPU 

// Attack target mode 
int g_attackTarget = 0; // 0 = player attacks CPU (vsComputer), 1 = player1 attacks player2 (vsPlayer), 2 = player2 attacks player1 (vsPlayer)

// Boards (global so prototypes stay unchanged while functions use global boards)
char g_playerActual[10][10];   // Player (or Player1) actual ships
char g_playerVisible[10][10];  // Player's visible board (their ships + hits/misses/#)
char g_cpuActual[10][10];      // CPU (or Player2) actual ships
char g_cpuHidden[10][10];      // What the player sees of CPU board ('~','X','O','#')
int g_shipColor = 7; // default background color for ship display

// Color codes (background values used with setColor)
const int BLACK = 0;
const int BLUE = 1;
const int GREEN = 2;
const int CYAN = 3;
const int RED = 4;
const int MAGENTA = 5;
const int YELLOW = 6;
const int WHITE = 7;


// --------- File Handling Functions -------
void save_Score(const string& name, int score) {
    ofstream file("leaderboard.txt", ios::app);

    if (!file) {
        cout << "Error: could not open leaderboard file!" << endl;
        return;
    }

    file << name << " " << score << endl;
    file.close();
}

// ---------- Helper functions  ----------
void setColor(int textColor, int bgColor) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), bgColor * 16 + textColor);
}

void clearScreen() {
    system("CLS");
}

void waitForKey() {
    cout << "(Press any key to continue...)" << endl;
    getch();
}

void instructions () {
    system ("CLS");
       cout << "=======================" << endl;
       cout << "|     INSTRUCTIONS    |"<< endl;
       cout << "======================= \n" << endl;
       cout << "1.Place your ships on the board. " << endl;
       cout << "2.You and the computer take turns firing shots. " << endl;
       cout << "3.'O' means MISS, 'X' means HIT. " << endl;
       cout << "4.Sink all enemy ships to win! " << endl;
       cout << "5.Your score is based on accuracy and speed. " << endl;
       cout << "-------------------------------------------" << endl;
       waitForKey();
}

void leaderboard() {
 system ("CLS");
	   cout << "=======================" << endl;
       cout << "|     LEADERBORD      |"<< endl;
       cout << "======================= \n" << endl;
       ifstream fin("leaderboard.txt");
    if (!fin.is_open()) {
        cout << "No leaderboard file found yet.\n";
        waitForKey();
        return;
    }
    string line;
    while (getline(fin, line)) {
        cout << line << '\n';
    }
    fin.close();
    waitForKey();
    
       
}

void saveScore(string playerName, int score) {
    ofstream file("leaderboard.txt", ios::app);  // append mode
    if (!file) {
        cout << "Error opening leaderboard file!\n";
        return;
    }
    file << playerName << " " << score << endl;
    file.close();
}

int Exit() {
	system ("CLS");
	cout << " Thank you For Playing ! " << endl;
    cout << "CREDITS :" << endl;
    cout << "Sheikh Ubab Anjum 25i-2157" << endl;
    cout << "Tehreem Rasool 25i-3149" << endl; 
    getch();
    exit(0);  // To end the program
}

// initializeBoard and clearBoard do the same task
void initializeBoard(char board[10][10]) {
    for (int r = 0; r < 10; r++)
        for (int c = 0; c < 10; c++)
            board[r][c] = '~';
}
void clearBoard(char board[10][10]) { initializeBoard(board); }

// Print board with borders; hideShips=true replaces ship symbols with '~'
void printBoard(char board[10][10], bool hideShips) {
    cout << "       0     1     2     3     4     5     6     7     8     9  " << endl;
    cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
    for (int r = 0; r < 10; r++) {
        cout << "  " << r << " |";
        for (int c = 0; c < 10; c++) {
            char cell = board[r][c];
            if (hideShips && (cell == 'C' || cell == 'B' || cell == 'R' || cell == 'S' || cell == 'D'))
                cell = '~';

            if (cell == 'X') {
                setColor(WHITE, RED);
                cout << "  X  ";
                setColor(WHITE, BLACK);
            }
            else if (cell == 'O') {
                setColor(BLACK, 8);
                cout << "  O  ";
                setColor(WHITE, BLACK);
            }
            else if (cell == '~') {
                setColor(WHITE, BLUE);
                cout << "  ~  ";
                setColor(WHITE, BLACK);
            }
            else if (cell == '#') {
                setColor(WHITE, MAGENTA);
                cout << "  #  ";
                setColor(WHITE, BLACK);
            }
            else {
                // ship letter (C,B,R,S,D)
                setColor(WHITE, g_shipColor);
                cout << "  " << cell << "  ";
                setColor(WHITE, BLACK);
            }
            cout << "|";
        }
        cout << endl;
        cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
    }
}

// Count how many distinct ship types still exist on actual board
int countShipsAlive(char actualBoard[10][10]) {
    bool foundC = false, foundB = false, foundR = false, foundS = false, foundD = false;
    for (int r = 0; r < 10; r++)
        for (int c = 0; c < 10; c++) {
            char ch = actualBoard[r][c];
            if (ch == 'C') foundC = true;
            if (ch == 'B') foundB = true;
            if (ch == 'R') foundR = true;
            if (ch == 'S') foundS = true;
            if (ch == 'D') foundD = true;
        }
    int alive = 0;
    if (foundC) alive++;
    if (foundB) alive++;
    if (foundR) alive++;
    if (foundS) alive++;
    if (foundD) alive++;
    return alive;
}

// Whether a char is a ship on the actual board
bool isShipChar(char ch) {
    return (ch == 'C' || ch == 'B' || ch == 'R' || ch == 'S' || ch == 'D');
}

// Checks if shipSymbol is fully hit: compare actualBoard positions with hidden hits (hidden uses 'X')
bool isShipSunk(char actualBoard[10][10], char hiddenBoard[10][10], char shipSymbol) {
    for (int r = 0; r < 10; r++)
        for (int c = 0; c < 10; c++)
            if (actualBoard[r][c] == shipSymbol)
                if (hiddenBoard[r][c] != 'X') return false;
    return true;
}

// Mark sunk ship positions on hidden board as '#' and remove ship chars from actual board
void colorSunkShip(char hiddenBoard[10][10], char actualBoard[10][10], char shipSymbol) {
    for (int r = 0; r < 10; r++) {
        for (int c = 0; c < 10; c++) {
            if (actualBoard[r][c] == shipSymbol) {
                hiddenBoard[r][c] = '#';   // show sunk on visible board
                actualBoard[r][c] = '~';   // remove from actual board to reduce ship count
            }
        }
    }
}

// Place ships randomly (Carrier, Battleship, Cruiser, Submarine, Destroyer)
void setRandomShips(char board[10][10]) {
    int sizes[5] = {5, 4, 3, 3, 2};
    char symbols[5] = {'C', 'B', 'R', 'S', 'D'};
    for (int i = 0; i < 5; i++) {
        while (true) {
            int r = rand() % 10;
            int c = rand() % 10;
            int dir = rand() % 2; // 0 horiz, 1 vert
            bool ok = true;
            if (dir == 0) { // horizontal
                if (c + sizes[i] > 10) ok = false;
                else {
                    for (int k = c; k < c + sizes[i]; k++) if (board[r][k] != '~') { ok = false; break; }
                }
            } else { // vertical
                if (r + sizes[i] > 10) ok = false;
                else {
                    for (int k = r; k < r + sizes[i]; k++) if (board[k][c] != '~') { ok = false; break; }
                }
            }
            if (!ok) continue;
            if (dir == 0) for (int k = c; k < c + sizes[i]; k++) board[r][k] = symbols[i];
            else for (int k = r; k < r + sizes[i]; k++) board[k][c] = symbols[i];
            break;
        }
    }
}

// Triple-screen view: left small = cpuHidden with '.' for unknowns, center big cpuHidden with colors, right playerVisible
void printTripleScreen(char enemySmall[10][10], char cpuHidden[10][10], char playerVisible[10][10]) {
    clearScreen();
    cout << " ENEMY BOARD" << setw(58) << "CPU BOARD" << setw(45) << "PLAYER BOARD\n\n";
    cout << "    0 1 2 3 4 5 6 7 8 9";
    cout << setw(71) << "0     1     2     3     4     5     6     7     8     9";
    cout << setw(35) << "0 1 2 3 4 5 6 7 8 9\n";
    cout << setw(36) << "" << "+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+\n";

    for (int r = 0; r < 10; r++) {
        // left small
        cout << "  " << r << " ";
        for (int c = 0; c < 10; c++)
            cout << (enemySmall[r][c] == 0 ? '.' : enemySmall[r][c]) << " ";

        cout << setw(10) << "";

        // center big
        cout << r << " |";
        for (int c = 0; c < 10; c++) {
            char cell = cpuHidden[r][c];
            if (cell == 'X') { 
                setColor(WHITE, RED);
                 cout << "  X  ";
                  setColor(WHITE, BLACK);
                 }
            else if (cell == 'O') { 
                setColor(BLACK, 8);
                 cout << "  O  ";
                  setColor(WHITE, BLACK); 
                }
            else if (cell == '#') { setColor(WHITE, MAGENTA);
                 cout << "  #  ";
                  setColor(WHITE, BLACK);
                 }
            else { 
                setColor(WHITE, BLUE);
                 cout << "  ~  ";
                  setColor(WHITE, BLACK);
                 }
            cout << "|";
        }

        cout << setw(10) << "";

        // right player visible
        cout << r << " ";
        for (int c = 0; c < 10; c++) cout << playerVisible[r][c] << " ";

        cout << endl;
        cout << setw(36) << "" << "+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+\n";
    }
    cout << endl;
}

// ---------- Attack functions  ----------

// Prototype: playerAttack(char opponentBoard[10][10], int &playerScore)

// Corrected playerAttack: updates the correct shot counter when a ship is sunk.
void playerAttack(char opponentBoard[][10], int &playerScore)
{
    int r, c;

    // Player selects coordinates (validate against CPU HIDDEN board)
    while (true) {
        cout << "\nEnter Row (0-9): ";
        cin >> r;
        cout << "Enter Column (0-9): ";
        cin >> c;

        if (r < 0 || r > 9 || c < 0 || c > 9) {
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (g_cpuHidden[r][c] == 'X' || g_cpuHidden[r][c] == 'O' || g_cpuHidden[r][c] == '#') {
            cout << "Already attacked. Try again.\n";
            continue;
        }
        break;
    }

    // MISS
    if (!isShipChar(g_cpuActual[r][c])) {
        g_cpuHidden[r][c] = 'O';
        cout << "MISS!\n";
        return;
    }

    // HIT
    char ship = g_cpuActual[r][c];
    g_cpuHidden[r][c] = 'X';
    cout << "HIT on ship " << ship << "!\n";

    // Check if ship is sunk
    if (isShipSunk(g_cpuActual, g_cpuHidden, ship)) {
        cout << "You SANK the enemy's " << ship << "!\n";

        // Mark ship as sunk
        colorSunkShip(g_cpuHidden, g_cpuActual, ship);

        // ---- CORRECT SHOT COUNT UPDATE ----
        // Only playerShots changes when CPU ships decrease
        g_playerShots = countShipsAlive(g_cpuActual) + 1;
    }
}




// computerAttack(playerBoard, computerScore) - CPU attacks player's actual board.

void computerAttack(char playerBoard[10][10], int &cpuScore)
{
    int r, c;

    // CPU chooses an un-attacked location on PLAYER VISIBLE
    while (true) {
        r = rand() % 10;
        c = rand() % 10;

        if (g_playerVisible[r][c] != 'X' &&
            g_playerVisible[r][c] != 'O' &&
            g_playerVisible[r][c] != '#')
            break;
    }

    cout << "\nCPU attacks (" << r << ", " << c << ")\n";

    // MISS
    if (!isShipChar(g_playerActual[r][c])) {
        g_playerVisible[r][c] = 'O';
        cout << "CPU MISSED!\n";
        return;
    }

    // HIT
    char ship = g_playerActual[r][c];
    g_playerVisible[r][c] = 'X';
    cout << "CPU HIT your " << ship << "!\n";

    // Check if ship is sunk
    if (isShipSunk(g_playerActual, g_playerVisible, ship)) {
        cout << "CPU SANK your " << ship << "!\n";

        // Mark sunk ship
        colorSunkShip(g_playerVisible, g_playerActual, ship);

        // ---- CORRECT SHOT COUNT UPDATE ----
        // Only cpuShots changes when PLAYER ships decrease
        g_cpuShots = countShipsAlive(g_playerActual) + 1;
    }
}



// ---------- vsComputer implementation ----------
void vsComputer(char playerBoard[10][10], char computerBoard[10][10]) {
    clearScreen();
    cout << "Starting Player vs Computer...\n";

    string player_name;
    cout << "Enter Player Name\n";
     cin.ignore();
     getline(cin,player_name);

    // Initialize visible/hidden boards
    initializeBoard(g_playerVisible);
    initializeBoard(g_cpuHidden);
    initializeBoard(g_playerActual);
    initializeBoard(g_cpuActual);

    int p1Score = 0;
    int cpuScore = 0;

    g_player1Score = 0;
    g_player2Score = 0;

    // Choose placement: manual or random for player; CPU random
    int placementChoice = 0;
    cout << "Choose ship placement for player:\n1. Random\n2. Manual\nEnter choice: ";
    cin >> placementChoice;

    if (placementChoice == 1) {
        setRandomShips(g_playerActual);
    } else {
        // manual placement for player
        string names[5] = {"Carrier","Battleship","Cruiser","Submarine","Destroyer"};
        int sizes[5] = {5,4,3,3,2};
        char symbols[5] = {'C','B','R','S','D'};
        for (int i = 0; i < 5; i++) {
            int row, col;
            char orientation;
            while (true) {
                clearScreen();
                cout << "Placing your " << names[i] << " (size " << sizes[i] << ")\n";
                printBoard(g_playerActual, false);
                cout << "Enter Row (0-9): ";
                cin >> row;
                cout << "Enter Column (0-9): ";
                cin >> col;
                cout << "Orientation (H/V): ";
                cin >> orientation;
                bool ok = true;
                if (orientation == 'H' || orientation == 'h') {
                    if (col + sizes[i] > 10) ok = false;
                    else {
                        for (int k = col; k < col + sizes[i]; k++) if (g_playerActual[row][k] != '~') ok = false;
                    }
                } else {
                    if (row + sizes[i] > 10) ok = false;
                    else {
                        for (int k = row; k < row + sizes[i]; k++) if (g_playerActual[k][col] != '~') ok = false;
                    }
                }
                if (!ok) {
                    cout << "Invalid placement. Try again.\n";
                    waitForKey();
                    continue;
                }
                // place
                if (orientation == 'H' || orientation == 'h') {
                    for (int k = col; k < col + sizes[i]; k++) g_playerActual[row][k] = symbols[i];
                } else {
                    for (int k = row; k < row + sizes[i]; k++) g_playerActual[k][col] = symbols[i];
                }
                break;
            }
        }
    }

    clearScreen();
    cout << "\n====== YOUR FINAL SHIP PLACEMENT ======\n\n";
    printBoard(g_playerActual, false);    // show ships
    cout << "\nYour ships are ready! Press any key to continue...";
    getch();
    clearScreen();

    // CPU random ships
    setRandomShips(g_cpuActual);

    // Player visible should show player's ships initially
    for (int r = 0; r < 10; r++)
        for (int c = 0; c < 10; c++)
            g_playerVisible[r][c] = g_playerActual[r][c];

    // enemySmall for left panel ('.' for unknowns)
    char enemySmall[10][10];
    for (int r = 0; r < 10; r++)
       for (int c = 0; c < 10; c++)
           enemySmall[r][c] = '.';

    // ---------- INITIAL SHOT COUNTS (set once after placement) ----------
    // Important: set initial shots using the ACTUAL boards (not visible/hidden).
    g_playerShots = countShipsAlive(g_cpuActual) + 1;    // player's shots depend on CPU ships alive
    g_cpuShots    = countShipsAlive(g_playerActual) + 1; // CPU's shots depend on player ships alive

    // Main game loop
    while (true) {
        // Keep scores in sync with local counters (if you later increment p1Score/cpuScore)
        g_player1Score = p1Score;
        g_player2Score = cpuScore;

        // Update enemySmall from cpuHidden for left panel
        for (int r = 0; r < 10; r++)
            for (int c = 0; c < 10; c++)
                enemySmall[r][c] = (g_cpuHidden[r][c] == '~' ? '.' : g_cpuHidden[r][c]);

        // PLAYER turn
        cout << "\n==== YOUR TURN (" << g_playerShots << " shots) ====\n";
        for (int s = 0; s < g_playerShots; s++) {
            // set attack target: player attacks CPU
            g_attackTarget = 0;
            // call playerAttack (prototype requires params but function uses globals)
            playerAttack(g_cpuActual, g_playerShots);

            // refresh enemySmall
            for (int r = 0; r < 10; r++)
                for (int c = 0; c < 10; c++)
                    enemySmall[r][c] = (g_cpuHidden[r][c] == '~' ? '.' : g_cpuHidden[r][c]);

            // refresh display
            printTripleScreen(enemySmall, g_cpuHidden, g_playerVisible);

            // immediate win detection (use actual board)
            if (countShipsAlive(g_cpuActual) == 0) {
                cout << "\nYOU WIN! All enemy ships destroyed!\n";
                save_Score(player_name, g_player1Score);
                save_Score("CPU", g_player2Score);
                waitForKey();
                return;
            }
        }

        cout << "\nPress any key â€” CPU TURN begins...";
        getch();

        // CPU turn
        cout << "\n==== CPU TURN (" << g_cpuShots << " shots) ====\n";
        for (int s = 0; s < g_cpuShots; s++) {
            // CPU attacks player's actual board
            computerAttack(g_playerActual, g_cpuShots);

            // refresh enemySmall and print
            for (int r = 0; r < 10; r++)
                for (int c = 0; c < 10; c++)
                    enemySmall[r][c] = (g_cpuHidden[r][c] == '~' ? '.' : g_cpuHidden[r][c]);

            printTripleScreen(enemySmall, g_cpuHidden, g_playerVisible);

            // immediate loss detection
            if (countShipsAlive(g_playerActual) == 0) {
                cout << "\nYOU LOST! All your ships were destroyed!\n";
                save_Score(player_name, g_player1Score);
                save_Score("CPU", g_player2Score);
                waitForKey();
                return;
            }

            Sleep(400);
        }

        cout << "\nPress any key for next combined turn...";
        getch();

        // NOTE:
        // Do NOT force-reset shot counts here. They get updated inside playerAttack/computerAttack whenever a ship is sunk.
        // However, to be safe in case ships were removed outside the attack functions, we also ensure they never fall below 1:
        if (g_playerShots < 1) g_playerShots = 1;
        if (g_cpuShots < 1) g_cpuShots = 1;
    }
}


//  (names prefixed with p_ to avoid conflicts) ----------


//to remove previous turn if the user says yes to change position
void p_removePreviousturn(char board[][10],int r, int c, int s ,char align)
{
    if(align == 'h' || align =='H')
    {
        for (int i = c; i < c+s; i++)
        {
            board[r][i] = '~';
        }
    }   
    else if(align == 'v' || align =='V')
    {
        for (int i = r; i < r+s; i++)
        {
            board[i][c] = '~';
        }           
    }
}

//placing ships
void p_shipPlacement(char board [][10] ,int r,int c,int s,char align)
{  
    if(align == 'h' || align =='H')
    {
        for (int i = c; i < c+s; i++)
        {
            board[r][i] = 'S';
        } 
    }
    else if(align == 'v' || align =='V')
    {
        for (int i = r; i < r+s; i++)
        {
            board[i][c] = 'S';
        }               
    }
}

void p_printBoard(char board[][10],int color)
{
     // Print column headers (hardcoded)
    cout << "       0     1     2     3     4     5     6     7     8     9  " << endl;

    // Top border
    cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
    // For Rows
    for (int r = 0; r < 10; r++) {
        cout << "  " << r << " |";

        for (int c = 0; c < 10; c++) {
            char cell = board[r][c];

             if (cell == 'S')
            {
                if (color ==1) {
                    setColor(0,2);cout<<"  S  ";setColor(7,0);}
                else if (color ==2) {
                    setColor(0,5);cout<<"  S  ";setColor(7,0);}
                else if (color ==3)
                    { setColor(0,6);cout<<"  S  ";setColor(7,0);}
                else if (color ==4)
                    { setColor(0,7);cout<<"  S  ";setColor(7,0);}
            }
            else {
                setColor(7, 1); cout << "  ~  "; setColor(7, 0);
            }

            cout << "|";
        }

        cout << endl;

    // Bottom border
    cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
    }
}

//check if the row column entered by user are valid
bool p_validPlacement (char board [][10], int r, int c, int n,char align)
{
    if (align == 'h' || align =='H')
    {
        if(c+n>10) return false;
        
        for(int i=c;i<n+c;i++)
        {
            if(board[r][i] != '~') return false;
        }
    return true;
    }

    if (align == 'v')
    {
        if(r+n>10) return false;
        for(int i=r;i<n+r;i++)
        {
            if(board[i][c] != '~') return false;
        }
        return true;
    }
    else return false;
}

void p_player1(char board1[][10], int shipsSank[5][5])
{
    int c,r,color;
    int count =0;
    char align;
    bool arr[5] = {false};
    int ships [5] = {5,4,3,3,2};   // SHIPS SIZES
    

    cout<<"Player 1"<<endl;
    
    cout<<"choose your battleship color:\n";
    cout<<"Green = 1\nMagenta = 2\nYellow = 3\nWhite = 4\n";
    cin>>color;                                                         
    while(color>4||color<=0)
    {
        cout<<"invalid choice of colors please enter between 1 and 4: ";
        cin>>color;
    }                                                         
    
    cout<<"Choose placement option: (1. Manual 2.Random)\n";
    int choice;
    cin>>choice;
    
    while(choice>2||choice<=0)
    {
        cout<<"Please enter 1 or 2: ";
        cin>>choice;
    }
        
    if (choice == 1)
    {
        while (count<5)
        {   
            cout<<"Player 1"<<endl;
            p_printBoard(board1,color);       
            cout<<"Select the ship:\n1.Aircraft Carrier\n2.Battle Ship\n3.Destroyer\n4.Submarine\n5.Patrol boat"<<endl;
            int boat;
            cin>>boat;
            while(boat>5||boat<=0)
            {
                cout<<"Please enter between 1 and 4: ";
                cin>>boat;
            }
            
            if (arr[boat-1]==true ) 
            {
                cout<<"This ship has been placed. press any key to select again"<<endl;
                getch();
                system("CLS"); continue;
            }
            
            int size = ships[boat-1];
            bool isApproved = false;
            while(! isApproved)
            {
                cout<<"Enter starting row: ";
                cin>>r;
                cout<<endl;
                cout<<"Enter starting column: ";
                cin>>c;
                cout<<endl;
                cout<<"Enter alignment vertical or horizontal: ";
                cin>>align;                                                     
                cout<<endl;
                bool isValid = p_validPlacement(board1,r,c,size,align);
                
                if(!isValid) 
                {
                    cout<<"Wrong placement of ship press any key to enter again"<<endl; continue;
                }
                system("CLS");
                
                p_shipPlacement(board1,r,c,size,align);
                p_printBoard(board1,color);
                
                char again;    
                cout<<"Do you want to change position again? (Y/N)";
                cin>>again;
            
        
        if(again == 'y' || again == 'Y')
        { 
            while (again !='n' && again != 'N')
            {
                p_removePreviousturn(board1,r,c,size,align);
                
                cout<<"Enter starting row: ";
                cin>>r;
                cout<<endl;
                cout<<"Enter starting column: ";
                cin>>c;
                cout<<endl;
                cout<<"Enter alignment vertical or horizontal: ";
                cin>>align;                                                     
                cout<<endl;
                bool isValid = p_validPlacement(board1,r,c,size,align);
                
                if(!isValid) 
                {
                    cout<<"Wrong placement of ship please enter again"<<endl; continue;
                }
                system("CLS");
                
                p_shipPlacement(board1,r,c,size,align);
                p_printBoard(board1,color);
                cout<<"Do you want to change position again? (Y/N)";
                cin>>again;   
            }
        }
        
        if(again == 'N' || again == 'n')
        {
            isApproved = true;
            arr[boat-1] = true;                    //boat has been placed
            count++;
            int a;
            int SR,SC,ER,EC;                                // keeping track of starting rows and column and ending rows and columns
            if (align == 'H' || align == 'h')                // to see what ships have been sank
            {
                a= 0;
                SR=r;
                SC=c;
                EC = size+c-1;
                ER = r;
            }
            if (align == 'V' || align == 'v') 
            {
                a=1;
                SR=r;
                SC=c;
                EC=c;
                ER=r+size-1;
            }
        
                
                shipsSank[boat-1][0] = a;
                shipsSank[boat-1][1] = SR;
                shipsSank[boat-1][2] = SC;
                shipsSank[boat-1][3] = ER;
                shipsSank[boat-1][4] = EC;
            
    }

}
    
    system("CLS");
    
    
}
p_printBoard(board1,color);
    cout<<"This is your final board";
    cout<<"Press any key to continue";
    getch();
    system("CLS");


}
    else{
        bool isTrue = false;
        char choice;
        while(!isTrue)
        {
        p_randomPlacement(board1,shipsSank,ships);
        p_printBoard(board1,color);
        cout<<"Are you satisfied with this board?(y/n)"<<endl;
            cin>>choice;
            if (choice=='y'|| choice =='Y') isTrue = true;
            else 
            {
                p_boardinitializing(board1,'~');
                system("CLS");
            }
        }
        cout<<"Press any key to continue";
        getch();
        system("CLS");
    }

}

void p_player2(char board2[][10], int shipsSank[5][5])
{
    int c,r,color;
    int count =0;
    char align;
    bool arr[5] = {false};
    int ships [5] = {5,4,3,3,2};   // SHIPS SIZES
      
    cout<<"Player 2"<<endl;
    
    cout<<"choose your battleship color:\n";
    cout<<"Green = 1\nMagenta = 2\nYellow = 3\nWhite = 4\n";
    cin>>color;
      
    while(color>4||color<=0)
    {
        cout<<"invalid choice of colors please enter between 1 and 4: ";
        cin>>color;
    }                                                         
    
    cout<<"Choose placement option: (1. Manual 2.Random)\n";
    int choice;
    cin>>choice;
    
    while(choice>2||choice<=0)
    {
        cout<<"Please enter 1 or 2: ";
        cin>>choice;
    }
        
    if (choice == 1)              //manual
    {
        
        while (count<5)
        {   
            cout<<"Player 2"<<endl;
            p_printBoard(board2,color);
            cout<<"Select the ship:\n1.Aircraft Carrier\n2.Battle Ship\n3.Destroyer\n4.Submarine\n5.Patrol boat"<<endl;
            int boat;
            cin>>boat;
            while(boat>5|| boat<=0)
            {
                cout<<"Please enter between 1 and 4: ";
                cin>>boat;
            }
            
            if (arr[boat-1]==true ) 
            {
                cout<<"This ship has been placed. press any key to select again"<<endl;
                getch();
                continue;
            }
            
            int size = ships[boat-1];
            bool isApproved = false;
            while(! isApproved)
            {
                cout<<"Enter starting row: ";
                cin>>r;
                cout<<endl;
                cout<<"Enter starting column: ";
                cin>>c;
                cout<<endl;
                cout<<"Enter alignment vertical or horizontal: ";
                cin>>align;                                                     
                cout<<endl;
                bool isValid = p_validPlacement(board2,r,c,size,align);
                
                if(!isValid) 
                {
                    cout<<"Wrong placement of ship please enter again"<<endl; continue;
                }
                system("CLS");
                
                p_shipPlacement(board2,r,c,size,align);
                p_printBoard(board2,color);
        
                char again;
                    
                cout<<"Do you want to change position again? (Y/N)";
                cin>>again;
        
        if(again == 'y' || again == 'Y')
        { 
            while (again !='n' && again != 'N')
            {
                p_removePreviousturn(board2,r,c,size,align);
                
                cout<<"Enter starting row: ";
                cin>>r;
                cout<<endl;
                cout<<"Enter starting column: ";
                cin>>c;
                cout<<endl;
                cout<<"Enter alignment vertical or horizontal: ";
                cin>>align;                                                     
                cout<<endl;
                bool isValid = p_validPlacement(board2,r,c,size,align);
                
                if(!isValid) 
                {
                    cout<<"Wrong placement of ship press any key to enter again"<<endl; 
                    system("CLS");
                    continue;
                }
                
                
                p_shipPlacement(board2,r,c,size,align);
                p_printBoard(board2,color);
                cout<<"Do you want to change position again? (Y/N)";
                cin>>again;   
            }
        }
        
        if(again == 'N' || again == 'n')
        {
            isApproved = true;
            arr[boat-1] = true;
            count++;
            int a;
            int SR,SC,ER,EC;
            if (align == 'H' || align == 'h') 
            {
                a= 0;
                SR=r;
                SC=c;
                EC = size+c-1;
                ER = r;
            }
            if (align == 'V' || align == 'v') 
            {
                a=1;
                SR=r;
                SC=c;
                EC=c;
                ER=r+size-1;
            }
        
                
                shipsSank[boat-1][0] = a;
                shipsSank[boat-1][1] = SR;
                shipsSank[boat-1][2] = SC;
                shipsSank[boat-1][3] = ER;
                shipsSank[boat-1][4] = EC;
                
        }
    }
    }
    system("CLS");
    p_printBoard(board2,color);
    cout<<"This is your final board";
    cout<<"Press any key to continue";
    getch();
    system("CLS"); 
}

    else{
        char choice;
        bool isTrue = false;
        while (!isTrue)
        {
            p_randomPlacement(board2,shipsSank,ships);
            p_printBoard(board2,color);
            cout<<"Are you satisfied with this board?(y/n)"<<endl;
            cin>>choice;
            if (choice=='y'|| choice =='Y') isTrue = true;
            
            else 
            {
                p_boardinitializing(board2,'~');
                system("CLS");
            }
        }
        
        cout<<"Press any key to continue";
        getch();
        system("CLS");
    }

}
void p_randomPlacement(char board[][10], int shipsSank[5][5], int shipSizes[5])   //random
{
    int sizes[5] = {5, 4, 3, 3, 2}; // typical Battleship sizes

    for (int i = 0; i < 5; i++)
    {
        bool placed = false;

        while (!placed)
        {
            int align = rand() % 2; // 0 = horizontal, 1 = vertical
            int r = rand() % 10;
            int c = rand() % 10;

            int length = sizes[i];

            bool canPlace = true;

            if (align == 0) // horizontal
            {
                if (c + length > 10) continue;

                for (int k = 0; k < length; k++)
                    if (board[r][c + k] != '~') canPlace = false;

                if (!canPlace) continue;

                for (int k = 0; k < length; k++)
                    board[r][c + k] = 'S';

                
                shipsSank[i][0] = 0;
                shipsSank[i][1] = r;
                shipsSank[i][2] = c;
                shipsSank[i][3] = r;
                shipsSank[i][4] = c + length - 1;

                shipSizes[i] = length;
                placed = true;
            }
            else // vertical
            {
                if (r + length > 10) continue;

                for (int k = 0; k < length; k++)
                    if (board[r + k][c] != '~') canPlace = false;

                if (!canPlace) continue;

                for (int k = 0; k < length; k++)
                    board[r + k][c] = 'S';

                
                shipsSank[i][0] = 1;
                shipsSank[i][1] = r;
                shipsSank[i][2] = c;
                shipsSank[i][3] = r + length - 1;
                shipsSank[i][4] = c;

                shipSizes[i] = length;
                placed = true;
            }
        }
    }
}

void p_printBattleGround(char board[][10], char playerBoard[][10], char enemyBoard[][10],bool sink[5],int ships[5][5])
{
     cout << "    ENEMY BOARD" << setw(90) << "Opponent" << setw(100) << "PLAYER BOARD\n\n";
     // Top number rows
    cout << "    0 1 2 3 4 5 6 7 8 9";
    cout << setw(108) << "     0     1     2     3     4     5     6     7     8     9  " ;
    cout << setw(81) << "0 1 2 3 4 5 6 7 8 9\n";
    for (int r = 0; r < 10; r++)
    {
        // LEFT DOT BOARD
        cout << " " << r << "  ";
        for (int c = 0; c < 10; c++)
            cout << enemyBoard[r][c] << " ";

        cout << "     "; 
        
        cout << setw(42)<<r << " ";
        for (int c = 0; c < 10; c++)
        {
            char cell = board[r][c];
            int s=0;
            for(int j=0;j<5;j++)
            {
                if(ships[j][1] <= r && ships[j][2] <=c && ships[j][3] >= r && ships[j][4]>=c) s= j;
            }
             if (cell == 'X') 
             {
                if(sink[s]==true)
                {
                    setColor(0, 5); cout << "  X  "; setColor(7,0);
                 }
             else{
                setColor(15, 12); cout << "  X  "; setColor(7,0);
            }
        }
        else if (cell == 'O') { setColor(0, 8); cout << "  O  "; setColor(7,0); }
           else { setColor(7, 1); cout << "  ~  "; setColor(7,0); }
            cout << "|";
        }

        cout << setw(57)<<" "; 
        // RIGHT DOT BOARD â€“ player's own
        cout << r << "  ";
        for (int c = 0; c < 10; c++)
            cout <<playerBoard[r][c] << " ";
           cout << setw(132)<<"    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+";
           cout << endl;
    }  
}
bool p_battleboardplacement(char board[][10],char enemyBoard[][10],int r,int c)
{
    if (enemyBoard[r][c] == 'X' || enemyBoard[r][c] == 'O') return false; // already shot
    if (board[r][c] == 'S') enemyBoard[r][c] = 'X';
    else enemyBoard[r][c] = 'O';
    return true;
}


bool p_isShip(char board[][10],int r, int c)
{
    if (board[r][c] == 'S') return true;
    
    return false;
}

void p_dotBoardPlacement(char board[][10],int r, int c,bool ship)
{
    if (ship) board[r][c] = 'x';   
    else board[r][c] = 'o';
}

void p_shipHit(char board[][10], int r, int c, int shipsSank[5][5], int shipSizes[5])
{
    if (board[r][c] != 'X') return; 

    for (int i = 0; i < 5; i++)
    {
        int align = shipsSank[i][0];  // 1 = vertical, 0 = horizontal
        int sr = shipsSank[i][1];   
        int sc = shipsSank[i][2];
        int er = shipsSank[i][3];
        int ec = shipsSank[i][4];

        // horizontal ship
        if (align == 0)
        {
            if (r == sr && c >= sc && c <= ec)
            {
                shipSizes[i]--;
                return;
            }
        }

        // vertical ship
        else
        {
            if (c == sc && r >= sr && r <= er)
            {
                shipSizes[i]--;
                return;
            }
        }
    }
}

void p_boardinitializing(char board[][10],char a)
{
     for (int i = 0; i < 10; i++)                         //initialized board for player 1 and player 2
    {
        for (int j = 0; j < 10; j++)
        {
            board[i][j] = a;
            
        }
    }
}

void p_battle(char board1[][10], char board2[][10],int shipsSank1[5][5], int shipsSank2[5][5])
{
    int ships1[5] ={5,4,3,3,2};
    int ships2 [5]={5,4,3,3,2};
    bool sink1[5]={false};
    bool sink2[5]={false};
    int p1 = 6;
    int p2 =6;
    int r,c;
    bool win = false;
    int sizes [5] = {5,4,3,3,2};
    char battleboard1[10][10];
    char battleboard2[10][10];
    p_boardinitializing(battleboard1,'~');
    p_boardinitializing(battleboard2,'~');
   
    char dotboard1 [10][10];
    char dotboard2 [10][10];
    
    p_boardinitializing(dotboard1,'.');
    p_boardinitializing(dotboard2,'.');
    
    //       GAME
    while (!win)
    {
    cout<<"Player 1"<<endl;
    p_printBattleGround(battleboard2,dotboard1,dotboard2,sink2,shipsSank2);
    for(int i=0;i<p1;i++)                            // player 1 turn
    {
        cout<<"Enter your attack: "<<endl;
        cout<<"Row: ";
        cin>>r;
        cout<<"Column: ";
        cin>>c;
        bool ship = p_isShip(board2,r,c);
        p_dotBoardPlacement(dotboard2,r,c,ship);
        bool newlyHit = p_battleboardplacement(board2, battleboard2, r, c);
        if (newlyHit) 
        {
            if (ship) p_score1++;
            else p_score1--;
            p_shipHit(battleboard2, r, c, shipsSank2, ships2);  
        }
        else {
            cout<<"This place has been selected before enter again"<<endl;
            i--;
        }   
    }
    for(int i=0;i<5;i++)
    {
        if(ships2[i]==0 && sink2[i]==false)
        {
            p2--;
            sink2[i]=true;
        }
    }
    
    system("CLS");
    
    p_printBattleGround(battleboard2,dotboard1,dotboard2,sink2,shipsSank2);
        win = true;
            for (int i = 0; i < 5; ++i) {
            if (ships2[i] != 0)
             { win = false; break; }
    }
    if (win == true) 
    {
        cout<<"Player 1 won"<<endl;
            cout<<"Player 1 score "<<p_score1<<endl;
        cout<<"player 2 score "<<p_score2<<endl;
         break;
    }
    cout<<"press any key to continue"<<endl;
    getch();
    system("CLS");
    
    cout<<"Player 2"<<endl;
    
    p_printBattleGround(battleboard1,dotboard2,dotboard1,sink1,shipsSank1);
    
    for(int i=0;i<p2;i++)                            // player 2 turn
    {
        cout<<"Enter your attack: "<<endl;
        cout<<"Row: ";
        cin>>r;
        cout<<"Column: ";
        cin>>c;
        bool ship = p_isShip(board1,r,c);
        p_dotBoardPlacement(dotboard1,r,c,ship);
        
        bool newlyHit = p_battleboardplacement(board1, battleboard1, r, c);
        if (newlyHit) 
        {
            if (ship) p_score2++;
            else p_score2--;
            p_shipHit(battleboard1, r, c, shipsSank1, ships1);
        }
        else {
            cout<<"This place has been selected before enter again"<<endl;
            i--;
        }       
    }
    for(int i=0;i<5;i++)
    {
        if(ships1[i]==0 && sink1[i]==false)
        {
            p1--;
            sink1[i]=true;
        }
    }
    
    system("CLS");
    p_printBattleGround(battleboard1,dotboard2,dotboard1,sink1,shipsSank1);
    
    win = true;  
    for (int i = 0; i < 5; ++i) 
    {
        if (ships2[i] != 0) { win = false; break; }
    }
    if (win == true) 
    {
        cout<<"Player 2 won"<<endl; 
        save_Score("Player 1", p_score1); cout << endl;
        save_Score("Player 2", p_score2);cout<<endl;
        break;
    }
    cout<<"press any key to continue"<<endl;
    
    getch();
    system("CLS");
    
    
    
}           
}

void p_voidvsPlayer()
{
    char board1[10][10];
    char board2[10][10];
    p_boardinitializing(board1,'~');
    p_boardinitializing(board2,'~');
    
    int shipsSank1[5][5] = {0};
    int shipsSank2[5][5] = {0};  // rows for ships (row 0 = size 5 ship) column for alignment,startingrow,startingcolumn,ending row,ending colum
    string name1,name2;
    cin.ignore();
    cout<<"Enter player 1 name: ";
    getline(cin,name1);
    
    cout<<"Enter player 2 name: ";
    getline(cin,name2);
    
    system("CLS");
    
    p_player1(board1,shipsSank1);
    p_player2(board2,shipsSank2);
    
    p_battle(board1,board2,shipsSank1,shipsSank2);
    
    
    waitForKey();   
    
}

// ---------- Integration: replace your vsPlayer with a wrapper that calls the partner's PvP ----------
void vsPlayer(char board1[10][10], char board2[10][10]) {
    // We call partner's PvP driver which manages its own boards and UI.
    p_voidvsPlayer();
}

// displayResult compares two scores (placeholder)
void displayResult(int player1Score, int player2Score) {
    cout << "\nFinal Scores â€” Player1: " << player1Score << "  Player2/CPU: " << player2Score << "\n";
    if (player1Score > player2Score) cout << "Player 1 wins by score!\n";
    else if (player2Score > player1Score) cout << "Player 2/CPU wins by score!\n";
    else cout << "It's a draw by score!\n";
}

// ---------- UI functions (your menu) ----------
void showGameMenu() {

    while (true) {
        system("CLS");
        cout << "=================================\n";
        cout << "--  BATTLESHIP SIM : THE GAME  --\n";
        cout << "=================================\n" << endl;
        cout << setw(25) << "--- Main Menu ---\n" << endl ;
        cout << "---------------------------------\n";
        cout << "1. Start Game \n";
        cout << "2. Instructions\n";
        cout << "3. View Leaderboard\n";
        cout << "4. Exit\n";
        cout << "---------------------------------\n" << endl;
        cout << "Enter Your Choice (1-4): ";

        cin >> Mode_choice;

        switch (Mode_choice) {

            case 1: {
                system("CLS");
                int mode;
                cout << "1. Player VS CPU" << endl;
                cout << "2. Player VS Player" << endl;
                cout << "Choose Mode (1-2): ";
                cin >> mode;

                if (mode == 1) {
                    // CPU mode (your own logic)

                    vsComputer(g_playerActual, g_cpuActual);
                }
                else if (mode == 2) {
                    p_voidvsPlayer();     // *** her PvP logic ***
                }
                break;  // return to menu
            }

            case 2:
                instructions();
                break;

            case 3:
                leaderboard();
                break;

            case 4:
                Exit();   // EXIT the program
                return;   // SAFETY
                break;

            default:
                cout << "Invalid choice! Press any key...";
                getch();
                break;
        }
    }
}

