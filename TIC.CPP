#include <iostream.h>
#include <conio.h>
#include<string.h>
#include<dos.h>
#include <stdio.h>   // for gets()
#include <stdlib.h>  // for exit()

// --- Global board ---
char board[3][3];

// --- Utility: set up board with '1'..'9' ---
void resetBoard() {
    char ch = '1';
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            board[i][j] = ch++;
}

// --- Small beep (nice) ---
void beepShort() {
    sound(1000);    // frequency
    delay(110);
    nosound();
}

// --- Longer attention beep ---
void beepLong() {
    sound(700);
    delay(250);
    nosound();
}

// --- Nice animated title at top ---
void showTitleAnimated() {
    clrscr();
    int startX = 30;
    const char *title = "T I C   T A C   T O E";
    for(int x = 1; x <= startX; x++) {
        clrscr();
        textbackground(BLUE);
        textcolor(WHITE);
        gotoxy(x,2);
        cprintf(title);
        delay(20);
    }
    // small glow animation
    for(int k=0;k<3;k++){
        textbackground(BLUE);
        textcolor(LIGHTCYAN);
        gotoxy(startX,2); cprintf(title);
        beepShort();
        delay(120);
        textcolor(WHITE);
        gotoxy(startX,2); cprintf(title);
        delay(80);
    }
    textbackground(BLACK);
    textcolor(LIGHTGRAY);
}

// --- Draw border box with a message in top-left area ---
void drawBorderAndInfo(const char *p1, const char *p2) {
    clrscr();
    int left = 8, top = 4;
    int width = 64, height = 16;
    // top border
    textcolor(YELLOW);
    for(int x=left; x<=left+width; x++) {
        gotoxy(x, top);
        cprintf("-");
    }
    // sides
    for(int y=top+1; y<=top+height; y++) {
        gotoxy(left, y);   cprintf("|");
        gotoxy(left+width, y); cprintf("|");
    }
    // bottom border
    for(x=left; x<=left+width; x++) {
        gotoxy(x, top+height);
        cprintf("-");
    }

    // Info area
    textcolor(LIGHTGREEN);
    gotoxy(left+3, top+2); cprintf("Players:");
    textcolor(LIGHTCYAN);
    gotoxy(left+14, top+2); cprintf("1) ");
    cprintf(p1);
    gotoxy(left+14, top+3); cprintf("2) ");
    cprintf(p2);

    textcolor(LIGHTGRAY);
    gotoxy(left+3, top+5); cprintf("Controls: Enter a number 1-9 to place your symbol.");
    gotoxy(left+3, top+6); cprintf("Invalid move shows a message and you try again.");
}

// --- Display the board inside the border area, with colors ---
void displayBoard() {
    // coordinates to place the board
    int bx = 20, by = 8;
    // draw grid background
    textcolor(WHITE);
    // Row 0
    gotoxy(bx, by);     cprintf("  %c  |  %c  |  %c  ", board[0][0], board[0][1], board[0][2]);
    gotoxy(bx, by+1);   cprintf(" ----+-----+---- ");
    // Row 1
    gotoxy(bx, by+2);   cprintf("  %c  |  %c  |  %c  ", board[1][0], board[1][1], board[1][2]);
    gotoxy(bx, by+3);   cprintf(" ----+-----+---- ");
    // Row 2
    gotoxy(bx, by+4);   cprintf("  %c  |  %c  |  %c  ", board[2][0], board[2][1], board[2][2]);
}

// --- Check winning condition; return 'X', 'O' or 'N' ---
char checkWin() {
    // rows
    for(int i=0;i<3;i++)
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];

    // columns
    for(i=0;i<3;i++)
        if(board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];

    // diagonals
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if(board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];

    return 'N';
}

// --- Print a centered message in the box area (animated) ---
void showCenteredMessage(const char *msg) {
    int left = 8, top = 4;
    int width = 64;
    int x = left + (width/2) - (strlen(msg)/2);
    int y = top + 10;
    for(int k=0;k<2;k++){
        textcolor(LIGHTMAGENTA);
        gotoxy(x, y); cprintf(msg);
        beepShort();
        delay(150);
        gotoxy(x, y); cprintf(msg);
        delay(80);
    }
}

// --- Main ---
void main() {
    clrscr();
    // Player names
    char p1[30], p2[30];
    textcolor(LIGHTCYAN);
    gotoxy(20,6); cprintf("Enter Player 1 name: ");
    gets(p1);                 // allow spaces
    gotoxy(20,7); cprintf("Enter Player 2 name: ");
    gets(p2);

    // Show animated title
    showTitleAnimated();
    beepLong();

    // initialize board
    resetBoard();

    char turn = 'X';
    int move;
    char winner = 'N';

    // Use border + info (initial)
    drawBorderAndInfo(p1, p2);
    displayBoard();

    // Give a short intro message
    gotoxy(20,15); textcolor(LIGHTGRAY); cprintf("Get ready!");
    delay(700);

    // Game loop: max 9 moves
    for(int i=0; i<9; i++) {
        drawBorderAndInfo(p1, p2);
        displayBoard();

        // show whose turn with colors and small animation
        if(turn == 'X') {
            textcolor(LIGHTRED);
            gotoxy(22,14); cprintf("Turn: ");
            gotoxy(28,14); cprintf(p1);
            gotoxy(48,14); cprintf("(X)");
        } else {
            textcolor(LIGHTBLUE);
            gotoxy(22,14); cprintf("Turn: ");
            gotoxy(28,14); cprintf(p2);
            gotoxy(48,14); cprintf("(O)");
        }
        textcolor(LIGHTGRAY);
        gotoxy(22,16); cprintf("Enter position (1-9): ");
        gotoxy(44,16); // place cursor near input

        // get move
        cin >> move;

        // convert 1-9 to row/col
        int r = (move - 1) / 3;
        int c = (move - 1) % 3;

        // validate input number range
        if(move < 1 || move > 9) {
            gotoxy(22,18);
            textcolor(LIGHTRED);
            cprintf("Invalid number! Use 1-9. Press any key...");
            beepShort();
            getch();
            i--;
            continue;
        }

        // invalid move (cell used)
        if(board[r][c] == 'X' || board[r][c] == 'O') {
            gotoxy(22,18);
            textcolor(LIGHTRED);
            cprintf("Cell already taken! Press any key...");
            beepShort();
            getch();
            i--;
            continue;
        }

        // place the symbol
        board[r][c] = turn;
        // small place animation: flash the cell
        int bx = 20 + ((c) * 7); // approximate x of cell
        int by = 8 + ((r) * 2);
        for(int f=0; f<2; f++){
            textcolor((turn == 'X')?LIGHTRED:LIGHTBLUE);
            gotoxy(bx, by);
            cprintf(" %c ", board[r][c]);
            delay(120);
            textcolor(LIGHTGRAY);
            gotoxy(bx, by);
            cprintf(" %c ", board[r][c]);
            delay(80);
        }
        beepShort();

        // check winner
        winner = checkWin();
        if(winner == 'X' || winner == 'O') {
            drawBorderAndInfo(p1, p2);
            displayBoard();
            break;
        }

        // switch turn
        turn = (turn == 'X') ? 'O' : 'X';
    }

    // show final board
    drawBorderAndInfo(p1, p2);
    displayBoard();

    // final message and beep patterns
    if(winner == 'X') {
        showCenteredMessage("  !!  Winner: ");
        textcolor(LIGHTRED);
        gotoxy(30,14); cprintf(p1);
        gotoxy(54,14); cprintf("(X)");
        // victory sound pattern
        sound(900); delay(120); nosound(); delay(50);
        sound(1200); delay(120); nosound();
    } else if(winner == 'O') {
        showCenteredMessage("  !!  Winner: ");
        textcolor(LIGHTBLUE);
        gotoxy(30,14); cprintf(p2);
        gotoxy(54,14); cprintf("(O)");
        // victory sound pattern
        sound(700); delay(140); nosound(); delay(50);
        sound(1000); delay(140); nosound();
    } else {
        // draw
        showCenteredMessage("   --  It's a DRAW!  --");
        sound(500); delay(120); nosound();
    }

    textcolor(LIGHTGRAY);
    gotoxy(22,20); cprintf("Press any key to exit...");
    getch();
    clrscr();
}
