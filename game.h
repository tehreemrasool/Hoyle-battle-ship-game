void p_removePreviousturn(char board[][10],int r, int c, int s ,char align);
void p_shipPlacement(char board [][10] ,int r,int c,int s,char align);
void p_printBoard(char board[][10],int color);
bool p_validPlacement (char board [][10], int r, int c, int n,char align);
void p_player1(char board1[][10], int shipsSank[5][5]);
void p_player2(char board2[][10], int shipsSank[5][5]);
void p_randomPlacement(char board[][10], int shipsSank[5][5], int shipSizes[5]);
void p_printBattleGround(char board[][10], char playerBoard[][10], char enemyBoard[][10],bool sink[5],int ships[5][5]);
bool p_battleboardplacement(char board[][10],char enemyBoard[][10],int r,int c);
bool p_isShip(char board[][10],int r, int c);
void p_dotBoardPlacement(char board[][10],int r, int c,bool ship);
void p_shipHit(char board[][10], int r, int c, int shipsSank[5][5], int shipSizes[5]);
void p_boardinitializing(char board[][10],char a);
void p_battle(char board1[][10], char board2[][10],int shipsSank1[5][5], int shipsSank2[5][5]);
void p_voidvsPlayer();



void initializeBoard(char board[10][10]);
void printBoard(char board[10][10], bool hideShips);
void clearScreen();
void setRandomShips(char board[10][10]);
void vsComputer(char playerBoard[10][10], char computerBoard[10][10]);
void vsPlayer(char board1[10][10], char board2[10][10]); // <-- this will call partner's PvP
void playerAttack(char opponentBoard[10][10], int &playerScore);
void computerAttack(char playerBoard[10][10], int &computerScore);
void updateScore(int &score);
void showGameMenu();
void displayResult(int player1Score, int player2Score);
void clearBoard(char board[10][10]);