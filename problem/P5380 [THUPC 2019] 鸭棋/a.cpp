#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
#include <string>
using namespace std;

enum Piece
{
    none,
    captain,
    guard,
    elephant,
    horse,
    car,
    duck,
    soldier
};

string name[] = {
    "none",
    "captain",
    "guard",
    "elephant",
    "horse",
    "car",
    "duck",
    "soldier"
};

string col_name[] = {
    "blank", "red", "blue"
};

enum Color
{
    blank, red, blue
};


vector<vector<pair<Piece, Color>>> board;

int sgn(int x)
{
    return x ? (x < 0 ? -1 : 1) : 0;
}

bool game_over(void);
bool check(void);
bool valid(int, int, int, int);
void init_board(void);

int main(void)
{
    init_board();

    int Q;
    cin >> Q;

    while (Q--)
    {
        int sx, sy, tx, ty;
        cin >> sx, sy, tx, ty;

        if (!valid(sx, sy, tx, ty))
        {
            cout << "Invalid command\n";
            continue;
        }

        cout << col_name[board[sx][sy].second] << ' ' << name[board[sx][sy].first] << ';';
        if (board[tx][ty].first)
            cout << col_name[board[tx][ty].second] << ' ' << name[board[tx][ty].first] << ';';
        else
            cout << "NA" << ';';
        cout << check() ? "yes;" : "no;";
        cout << game_over() ? "yes\n" : "no\n";
    }
}


// 游戏结束
bool game_over(void)
{
    int cnt = 0;
    for (int x = 0; x < 10; ++x)
        for (int y = 0; y < 9; ++y)
            if (board[x][y].first == captain)
                ++cnt;
    
    return cnt == 2;
}


// 将军
bool check(void)
{
    for (int tx = 0; tx < 10; ++tx)
        for (int ty = 0; ty < 9; ++ty)
            if (board[tx][ty].first == captain)
                for (int sx = 0; sx < 10; ++sx)
                    for (int sy = 0; sy < 9; ++sy)
                        if (valid(sx, sy, tx, ty))
                            return true;
}


// 移动有效
bool valid(int sx, int sy, int tx, int ty)
{
    if (game_over())
        return false;
    
    if (board[tx][ty].second == board[sx][sy].second)
        return false;

    if (sx < 0 || sx >= 10 || sy < 0 || sy >= 9 || tx < 0 || tx >= 10 || ty < 0 || ty >= 9)
        return false;

    int dx = tx - sx, dy = ty - sy;
    int ax = abs(dx), ay = abs(dy);
    int sgnx = sgn(dx), sgny = sgn(dy);
    auto [l, r] = minmax(ax, ay);
    
    switch (board[sx][sy].first)
    {  
    case captain:
        return l == 0 && r == 1;

    case guard:
        return l == 1 && r == 1;

    case elephant:
        return l == 2 && r == 2 &&
            !board[(sx + tx) / 2][(sy + ty) / 2].first;
    
    case horse:
        int kx = sx + (ax / 2) * sgnx, ky = sy + (ay / 2) * sgny;
        return l == 1 && r == 2 && !board[kx][ky].first;

    case car:
        if (l != 0)
            return false;
        
        for (int cx = sx + sgnx, cy = sy + sgny; cx != tx && cy != ty; cx += sgnx, cy += sgny)
            if (board[cx][cy].first)
                return false;
    
        return true;
    
    case duck:
        int kx = sx + (ax / 3) * sgnx, ky = sy + (ay / 3) * sgny;
        int kkx = sx + ((ax + 1) / 2) * sgnx, kky = sy + ((ay + 1) / 2) * sgny;
        return l == 2 && r == 3 && !board[kx][ky].first && !board[kkx][kky].first;

    case soldier:
        return r == 1;
    
    default:
        return false;
    }
}


void init_board(void)
{
    board.resize(10, vector<pair<Piece, Color>>(9, make_pair(none, blank)));

    board[0][4].first = board[9][4].first = captain;
    board[0][3].first = board[0][5].first = board[9][3].first = board[9][5].first = guard;
    board[0][2].first = board[0][6].first = board[9][2].first = board[9][6].first = elephant;
    board[0][1].first = board[0][7].first = board[9][1].first = board[9][7].first = horse;
    board[0][0].first = board[0][8].first = board[9][0].first = board[9][8].first = car;
    board[2][1].first = board[2][7].first = board[7][1].first = board[7][7].first = horse;

    for (int r = 0; r < 4; ++r)
        board[3][5 + r].first = board[3][5 - r].first = board[6][5 + r].first = board[6][5 - r].first = soldier;

    for (int x = 0; x < 5; ++x)
        for (int y = 0; y < 9; ++y)
            if (board[x][y].first)
                board[x][y].second = blue;
    
    for (int x = 5; x < 10; ++x)
        for (int y = 0; y < 9; ++y)
            if (board[x][y].first)
                board[x][y].second = red;
}


