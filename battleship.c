#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

//player input
char playerLetter;
int playerNumber;

//types of ships and their status - whether they were hit, missed, or haven't been tried yet
enum shipType { NO_SHIP, CARRIER, BATTLESHIP, CRUISER, SUBMARINE, DESTROYER };
enum shipStatus { UNTRIED, HIT, MISS };

//grid pointers for player
enum shipType **shipGrid;
enum shipStatus **shotGrid;

//grid pointers for computer
enum shipType **computerShipGrid;
enum shipStatus **computerShotGrid;

//Ship lengths
int shipLengths[] = {5, 4, 3, 2, 1}; // Carrier, Battleship, Cruiser, Submarine, Destroyer
char *shipNames[] = {"Carrier", "Battleship", "Cruiser", "Submarine", "Destroyer"};
char *shipSymbols[] = {"Car", "Bat", "Cru", "Sub", "Des"}; // shortcut names for ship names to make it look neater on the game grid

//computer grid setup
void SetupSinglePlayer(){
computerShipGrid = malloc(10 * sizeof(enum shipType*));
    computerShotGrid = malloc(10 * sizeof(enum shipStatus*));
    for (int i = 0; i < 10; i++) {
        computerShipGrid[i] = malloc(10 * sizeof(enum shipType));
        computerShotGrid[i] = malloc(10 * sizeof(enum shipStatus));
        for (int j = 0; j < 10; j++) {
            computerShipGrid[i][j] = NO_SHIP;
            computerShotGrid[i][j] = UNTRIED;
        }
    }
// Randomly place ships
 for(int s = 0; s < 5; s++){
 bool placed = false;
        while (!placed) {
            int dir = rand()%2; // 0 horizontal, 1 vertical
            int row = rand()%10, col = rand()%10;
            int endRow = row, endCol = col;
            if (dir==0) endCol = col + shipLengths[s]-1;
            else endRow = row + shipLengths[s]-1;
            if (endRow>9 || endCol>9) continue;
            bool freeSpace = true;
            if (dir==0) for(int c=col;c<=endCol;c++) if(computerShipGrid[row][c]!=NO_SHIP) freeSpace=false;
            else for(int r=row;r<=endRow;r++) if(computerShipGrid[r][col]!=NO_SHIP) freeSpace=false;
            if(!freeSpace) continue;
            if(dir==0) for(int c=col;c<=endCol;c++) computerShipGrid[row][c]=s+1;
            else for(int r=row;r<=endRow;r++) computerShipGrid[r][col]=s+1;
            placed = true;
  }
 }
}


//free computer grids
void TeardownSinglePlayer(){
for(int i=0;i<10;i++){
        free(computerShipGrid[i]);
        free(computerShotGrid[i]);
 }
    free(computerShipGrid);
    free(computerShotGrid);
}


//Initialization function - starts the game
void initialization() { 
	srand(time(NULL));

 printf("Starting Battleship Game\n");

 //allocate grids dynamically
shipGrid = malloc(10 * sizeof(enum shipType*));
shotGrid = malloc(10 * sizeof(enum shipStatus*));

//initialize all cells (A-J and 1-9)
for(int i = 0; i < 10; i++){
 	shipGrid[i] = malloc(10 * sizeof(enum shipType));
        shotGrid[i] = malloc(10 * sizeof(enum shipStatus));
 for(int j = 0; j < 10; j++){
	shipGrid[i][j] = NO_SHIP;
	shotGrid[i][j] = UNTRIED;
  }
 }

// Allocate computer grids
    SetupSinglePlayer();

} //end initialization


//Teardown function - ends the game and frees all memory
void teardown() {

for(int i = 0; i < 10; i++){
    free(shipGrid[i]);
    free(shotGrid[i]);
}
free(shipGrid);
free(shotGrid);
TeardownSinglePlayer();
printf("Game Over\n");	//prints Game Over

}

// Displays the board
void displayShipGrid(enum shipType **grid, enum shipStatus **shots, bool showShips) {
      // Print column headers
    printf("    ");
    for(int c = 0; c < 10; c++)
        printf(" %2d  ", c);
    printf("\n");

    // Print rows
    for(int r = 0; r < 10; r++){
        printf("%c  ", 'A'+r);  // Row label
        for(int c = 0; c < 10; c++){
          if(shots[r][c]==HIT) printf(" XX |");
            else if(shots[r][c]==MISS) printf(" -- |");
            else if(showShips && grid[r][c]!=NO_SHIP) printf(" %s |", shipSymbols[grid[r][c]-1]);
            else printf("     |");
        }
        printf("\n");
    }
}

// Display shot grid (hits/misses only)
void displayShotGrid(enum shipStatus **shotGrid) {
    printf("    ");
    for(int c = 0; c < 10; c++) printf(" %2d  ", c);
    printf("\n");
    for(int r = 0; r < 10; r++){
        printf("%c  ", 'A'+r);
        for(int c = 0; c < 10; c++){
            if(shotGrid[r][c] == HIT) printf(" X  |");
            else if(shotGrid[r][c] == MISS) printf(" O  |");
            else printf("    |");
        }
        printf("\n");
    }
}

//Accept Input - asks the user for a letter and number so they can make a move
void acceptInput() {
printf("Enter a letter (A-J): ");	//Accepts a letter from A-J
scanf(" %c", &playerLetter);
printf("Enter a number (0-9): ");	//Accepts a number from 0-9
scanf("%d", &playerNumber);
}

//Update World function
int updateWorld(enum shipType **shipGrid, enum shipStatus **shotGrid, int row, int col) {

   // int row = playerLetter - 'A';
   // int col = playerNumber;

if(row < 0 || row > 9 || col < 0 || col > 9){
        printf("Invalid coordinates. Try again.\n");
        return -1; // invalid
    }

    if(shotGrid[row][col] != UNTRIED){
        printf("You already attacked this location. Try again.\n");
        return -1; // already tried
    }

    if(shipGrid[row][col] != NO_SHIP){
        shotGrid[row][col] = HIT;
        return 1; // hit
    } else {
        shotGrid[row][col] = MISS;
        return 0; // miss
    }
}

//Display World function  -  prints the result calculated above (Hit or Miss)
void displayWorld(int hit) {
if (hit == 1)
   printf("Hit!\n");
else 
   printf("Miss!\n");
}

//Place ships on the board
void placeShips() {
    for(int s = 0; s < 5; s++){
        bool placed = false;
        while(!placed){
            printf("Place your %s (%d squares). Example format: A0-A%d (horizontal) or A0-E0 (vertical):\n", shipNames[s], shipLengths[s], shipLengths[s]-1);

char input[10];
scanf("%s", input);
           
            if(strlen(input) < 5) {
		printf("Invalid input format. Try again.\n");
                continue;
}

           // Extract start/end positions
            char startRowChar = input[0];
            char endRowChar   = input[3];
            int startCol = input[1] - '0';
            int endCol   = input[4] - '0';
            
            int rowStart = startRowChar - 'A';
            int rowEnd   = endRowChar - 'A';
            int colStart = startCol;
            int colEnd   = endCol;

            //Check bounds
            if(rowStart < 0 || rowEnd > 9 ||
               colStart < 0 || colEnd > 9){
                printf("Invalid location, out of bounds.\n");
                continue;
            }

            //Check length matches
            int length = (rowStart == rowEnd) ? abs(colEnd - colStart) + 1 : abs(rowEnd - rowStart) + 1;
            if(length != shipLengths[s]){
                printf("Ship length mismatch. Should be %d.\n", shipLengths[s]);
                continue;
            }

           if (rowStart != rowEnd && colStart != colEnd) {
  	        printf("Diagonal ships not allowed.\n");
  	        continue;
	    }


            //Check if space is free
            bool freeSpace = true;
            if(rowStart == rowEnd){
                for(int c = colStart; c <= colEnd; c++)
                    if(shipGrid[rowStart][c] != NO_SHIP) 
			freeSpace = false;
            } else {
                for(int r = rowStart; r <= rowEnd; r++)
                    if(shipGrid[r][colStart] != NO_SHIP) 
			freeSpace = false;
            }
            if(!freeSpace){
                printf("Space already occupied. Try again.\n");
                continue;
            }

            //Place the ship
            if(rowStart == rowEnd){
                for(int c = colStart; c <= colEnd; c++)
		    shipGrid[rowStart][c] = s+1;
            } else {
                for(int r = rowStart; r <= rowEnd; r++) 
		    shipGrid[r][colStart] = s+1;
            }
            placed = true;
            displayShipGrid(shipGrid, shotGrid, true);
        }
    }
}

// Check if all ships are sunk
bool allShipsSunk(enum shipType **grid, enum shipStatus **shots) {
    for(int r = 0; r < 10; r++)
        for(int c = 0; c < 10; c++)
            if(grid[r][c] != NO_SHIP && shots[r][c] != HIT)
                return false;
    return true;
}



//player attacks computer
int MakeSinglePlayerShot(int row, int col) {
    return updateWorld(computerShipGrid, computerShotGrid, row, col);
}
//computer chooses random untried square 
void GetSinglePlayerShot(int *row, int *col) {
    do {
        *row = rand()%10;
        *col = rand()%10;
    } while(computerShotGrid[*row][*col]==HIT || computerShotGrid[*row][*col]==MISS);
}

//update computer shot grid
void SinglePlayerResponse(enum shipStatus **shots, int row, int col, int hit) {
    if(hit==1) shots[row][col]=HIT;
    else shots[row][col]=MISS;
}

//check if a player won
bool SinglePlayerDidWin(enum shipType **grid, enum shipStatus **shots) {
    return allShipsSunk(grid, shots);
}

//Network helper functions
int MakeTwoPlayerShot(int sock, int row, int col){
    char buf[2] = {row, col};	//row and col as bytes 
    send(sock, buf, 2, 0); // send move
    char result;
    recv(sock, &result, 1, 0);  //wait for hit/miss from opponent 
    return (int)result;
}

void TwoPlayerResponse(int sock, enum shipType **grid, enum shipStatus **shots){
    char buf[2];
    recv(sock, buf, 2, 0);
    int row = buf[0], col = buf[1];
    int hit = updateWorld(grid, shots, row, col);
    char result = (char)hit;
    send(sock, &result, 1, 0);
    printf("Opponent attacked %c%d: %s\n", 'A'+row, col, hit ? "Hit" : "Miss");
}

bool TwoPlayerDidWin(enum shipType **grid, enum shipStatus **shots){
    return allShipsSunk(grid, shots);
}

int main(int argc, char* argv[]) {

//check how many arguments were passed
int mode = 1; 	//1 = single, 2 = server, 3 = client 
int sock = -1;
int port;
char *ipAddress = NULL;

if(argc == 1){
 //single player mode
 printf("Single Player Mode\n");
 mode = 1;
} else if(argc == 2){
 //server mode
 printf("Server Mode\n");
 mode = 2;
} else if(argc == 3){
 //client mode
 printf("Client Mode\n");
 mode = 3;
} else {
 printf("Playing Single Player\n");
 mode = 1;
}

bool gameOver = false;	
//gameOver - if the gameOver method is 0, it will be true in the while loop below, allowing the player to play the game. After the game ends, the player is asked if they want to play again, if they do they will type 0 so the loop can repeat. 

initialization();   //Calling Initialization in main
placeShips();	//lets the player place ships before playing the game

//if server played then do this
if(mode == 2){
 port = atoi(argv[1]);
printf("Port: %d\n", port);

//setting up the socket in the server 
int server = socket(AF_INET, SOCK_STREAM, 0);
if(server < 0){
 perror("Socket creation failed");
exit(1);
}

//fill in sockaddr
struct sockaddr_in address;
address.sin_family = AF_INET;
address.sin_port = htons(port);
address.sin_addr.s_addr = INADDR_ANY;

//bind the socket
if(bind(server, (struct sockaddr*)&address, sizeof(address)) < 0){
    perror("Bind failed");
    exit(1);
}

//listen for connection
if(listen(server, 1) < 0){
 perror("Listen failed");
 exit(1);
}
 printf("Waiting for client to connect...\n");

//accept a client 
socklen_t addrlen = sizeof(address);
sock = accept(server, (struct sockaddr*)&address, &addrlen);
if(sock < 0){
    perror("Accept failed");
    exit(1);
}
printf("Client connected!\n");

}

//client mode
if(mode == 3){
 ipAddress = argv[1];
 port = atoi(argv[2]);
 printf("IP: %s\n", ipAddress);
 printf("Port: %d\n", port);
        
sock = socket(AF_INET, SOCK_STREAM, 0);
 if(sock<0){ 
  perror("Socket creation failed"); 
  exit(1);
}
        struct sockaddr_in serv_addr;
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(port);
          if(inet_pton(AF_INET, ipAddress, &serv_addr.sin_addr)<=0){ 
           perror("Invalid address"); 
           exit(1);
}
        if(connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr))<0){ 
         perror("Connect failed");
         exit(1);
}
        printf("Connected to server!\n");
}

//game loop 
gameOver = false;
while(!gameOver) {

if(mode == 1){
  printf("\nYour Shots:\n");
  displayShotGrid(computerShotGrid);

  acceptInput();		//Calling the acceptInput function and getting the player input
  int hit = MakeSinglePlayerShot(playerLetter- 'A', playerNumber);	//Calling the MakeSinglePlayerShot function which calculates if the number is a hit or miss
  if(hit == -1) continue;
  displayWorld(hit);		//Calling the displayWorld function which displays the result (hit or miss)

if(SinglePlayerDidWin(computerShipGrid, computerShotGrid)){
            printf("Congratulations! You sank all computer ships!\n");
	    gameOver = true;
            break;
        }

//check if computer turn
int columnRow;
int columnCol;
GetSinglePlayerShot(&columnRow, &columnCol);
int computerHit = updateWorld(shipGrid, shotGrid, columnRow, columnCol);
        SinglePlayerResponse(shotGrid, columnRow, columnCol, computerHit);
        printf("Computer attacked %c%d and it was a %s!\n", 'A'+columnRow, columnCol, computerHit? "Hit":"Miss");

        if(SinglePlayerDidWin(shipGrid, shotGrid)){
            printf("Computer sank all your ships. You lose!\n");
	    gameOver = true;
            break;
        }
}//end mode = 1 loop
else if(mode==2){ // server attacks first
            printf("\nYour turn:\n");
            acceptInput();
            int hit = MakeTwoPlayerShot(sock, playerLetter-'A', playerNumber);
            displayWorld(hit);

            if(TwoPlayerDidWin(computerShipGrid, computerShotGrid)){
             printf("You sank all opponent ships! You win!\n"); 
             gameOver=true;
             break;
           }

            TwoPlayerResponse(sock, shipGrid, shotGrid);

            if(TwoPlayerDidWin(shipGrid, shotGrid)){
             printf("Opponent sank all your ships. You lose!\n"); 
             gameOver=true;
             break;
            }
        } //end mode = 2 loop
        else { // client goes second
            TwoPlayerResponse(sock, shipGrid, shotGrid);

            if(TwoPlayerDidWin(shipGrid, shotGrid)){
             printf("Opponent sank all your ships. You lose!\n"); 
             gameOver=true;
             break;
            }
            printf("\nYour turn:\n");
            acceptInput();
            int hit = MakeTwoPlayerShot(sock, playerLetter-'A', playerNumber);
            displayWorld(hit);
            if(TwoPlayerDidWin(computerShipGrid, computerShotGrid)){
             printf("You sank all opponent ships! You win!\n");
             gameOver=true;
             break;
            }
        } //end mode = 3 loop
    
}

teardown();   //Calling teardown after loop ends
if(sock > 0) close(sock);
return 0;

}