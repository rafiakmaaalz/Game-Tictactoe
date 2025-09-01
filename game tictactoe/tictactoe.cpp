#include <iostream>
#include <cstdlib> // Untuk rand() dan srand()
#include <ctime>   // Untuk time()

// Variabel global
char board[3][3];
char currentPlayer;

// Deklarasi fungsi
void initializeBoard();
void displayBoard();
void playerInput();
void computerMove();
char checkWin();
void switchPlayer();


// Mengatur papan ke kondisi awal
void initializeBoard() {
    char count = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = count++;
        }
    }
}

// Menampilkan papan permainan
void displayBoard() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif

    std::cout << "===== TIC TAC TOE =====\n";
    std::cout << "     |     |     \n";
    std::cout << "  " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << "  \n";
    std::cout << "_____|_____|_____\n";
    std::cout << "     |     |     \n";
    std::cout << "  " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << "  \n";
    std::cout << "_____|_____|_____\n";
    std::cout << "     |     |     \n";
    std::cout << "  " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << "  \n";
    std::cout << "     |     |     \n";
}

// Mengelola input pemain manusia
void playerInput() {
    int choice;
    std::cout << "\nGiliran Pemain " << currentPlayer << ". Pilih kotak (1-9): ";
    std::cin >> choice;

    while (std::cin.fail() || choice < 1 || choice > 9) {
        std::cout << "Input salah. Masukkan angka antara 1 dan 9: ";
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cin >> choice;
    }

    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if (board[row][col] == 'X' || board[row][col] == 'O') {
        std::cout << "Kotak sudah terisi! Coba lagi.\n";
        playerInput();
    } else {
        board[row][col] = currentPlayer;
    }
}

// Mengelola langkah komputer (AI Acak)
void computerMove() {
    int row, col;
    do {
        row = rand() % 3;
        col = rand() % 3;
    } while (board[row][col] == 'X' || board[row][col] == 'O');

    std::cout << "\nKomputer ('O') memilih langkah...\n";
    // Jeda singkat agar terasa seperti komputer "berpikir"
    for(long i = 0; i < 200000000; ++i); 
    
    board[row][col] = 'O';
}

// Mengecek kondisi menang atau seri
char checkWin() {
    for (int i = 0; i < 3; i++)
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return board[i][0];
    for (int i = 0; i < 3; i++)
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return board[0][i];
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return board[0][2];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O') return ' ';
    return 'D';
}

// Mengganti giliran pemain
void switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

// Fungsi utama program
int main() {
    srand(time(0)); // Inisialisasi generator angka acak
    char mainLagi;

    do {
        char mode;
        std::cout << "===== SELAMAT DATANG DI TIC TAC TOE =====\n";
        std::cout << "Pilih mode permainan:\n";
        std::cout << "1. Player vs Player\n";
        std::cout << "2. Player vs Computer\n";
        std::cout << "Pilihan Anda: ";
        std::cin >> mode;

        initializeBoard();
        currentPlayer = 'X';
        char winner = ' ';

        while (winner == ' ') {
            displayBoard();

            if (currentPlayer == 'X') {
                playerInput();
            } else { // Giliran 'O'
                if (mode == '1') {
                    playerInput();
                } else {
                    computerMove();
                }
            }

            winner = checkWin();
            if (winner == ' ') {
                switchPlayer();
            }
        }

        displayBoard();
        if (winner == 'D') {
            std::cout << "\nPermainan berakhir SERI!\n";
        } else {
            std::cout << "\nSelamat! Pemain " << winner << " MENANG!\n";
        }

        std::cout << "\nApakah Anda ingin bermain lagi? (y/n): ";
        std::cin >> mainLagi;

    } while (mainLagi == 'y' || mainLagi == 'Y');

    std::cout << "\nTerima kasih telah bermain!\n";

    return 0;
}