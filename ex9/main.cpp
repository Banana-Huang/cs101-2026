#include <iostream>
#include <cstdlib>
#include <limits>
using namespace std;

class TicTacToe
{
private:
    char board[10];
    int player;

public:
    // 建構子，初始化棋盤
    TicTacToe()
    {
        for (int i = 1; i <= 9; i++)
        {
            board[i] = '0' + i;
        }
        player = 1;
    }

    // 顯示棋盤
    void display()
    {
        system("cls");

        cout << "-- Tic Tac Toe --" << endl;
        cout << "Player 1 (X)  -  Player 2 (O)" << endl;
        cout << endl;

        for (int i = 1; i <= 9; i += 3)
        {
            cout << "     |     |     " << endl;
            cout << "  " << board[i] << "  |  "
                 << board[i + 1] << "  |  "
                 << board[i + 2] << endl;
            cout << "     |     |     " << endl;

            if (i < 7)
            {
                cout << "-----+-----+-----" << endl;
            }
        }

        cout << endl;
    }

    // 判斷是否獲勝
    bool checkWin()
    {
        // 橫排
        for (int i = 1; i <= 7; i += 3)
        {
            if (board[i] == board[i + 1] &&
                board[i + 1] == board[i + 2])
                return true;
        }

        // 直排
        for (int i = 1; i <= 3; i++)
        {
            if (board[i] == board[i + 3] &&
                board[i + 3] == board[i + 6])
                return true;
        }

        // 對角線
        if (board[1] == board[5] && board[5] == board[9])
            return true;

        if (board[3] == board[5] && board[5] == board[7])
            return true;

        return false;
    }

    // 判斷是否平手（確認沒有玩家獲勝後呼叫）
    bool checkDraw()
    {
        for (int i = 1; i <= 9; i++)
        {
            if (board[i] != 'X' && board[i] != 'O')
                return false;
        }

        return true;
    }

    // 執行遊戲
    void play()
    {
        int choice;
        char mark;

        while (true)
        {
            display();

            cout << "Player " << player
                 << ", 請輸入 [1~9] 的數字: ";

            if (!(cin >> choice))
            {
                if (cin.eof())
                    return;

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "請重新輸入下一步" << endl;
                system("pause");
                continue;
            }

            // 判斷輸入範圍及位置是否重複
            if (choice < 1 || choice > 9 ||
                board[choice] == 'X' ||
                board[choice] == 'O')
            {
                cout << "請重新輸入下一步" << endl;
                system("pause");
                continue;
            }

            // 決定玩家符號
            mark = (player == 1) ? 'X' : 'O';

            // 放置棋子
            board[choice] = mark;

            // 判斷勝負
            if (checkWin())
            {
                display();
                cout << "==>Player " << player << " win";
                cout << endl;
                break;
            }

            // 判斷平手
            if (checkDraw())
            {
                display();
                cout << "==>Game draw" << endl;
                break;
            }

            // 切換玩家
            player = (player == 1) ? 2 : 1;
        }
    }
};

int main()
{
    TicTacToe game;
    game.play();

    return 0;
}
