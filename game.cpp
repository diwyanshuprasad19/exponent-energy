#include "raylib.h"
#include <array>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <tuple>

constexpr int SIZE = 4;
constexpr int TARGET = 2048;
constexpr int TILE_SIZE = 120;
constexpr int GAP = 10;
constexpr int OFFSET = 70;
constexpr int SCREEN_WIDTH = 700;
constexpr int SCREEN_HEIGHT = 700;

using Grid = std::array<std::array<int, SIZE>, SIZE>;

struct GameState {
    Grid grid{};
    int score = 0;
    bool gameOver = false;
    bool win = false;
};

// ---------------------------------------------------------
// Utilities
// ---------------------------------------------------------
int random_int(int max_exclusive) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, max_exclusive - 1);
    return dist(rng);
}

int random_tile_value() {
    return (random_int(10) < 9) ? 2 : 4;
}

Grid new_grid() {
    Grid grid{};
    for (auto &row : grid) row.fill(0);
    return grid;
}

std::vector<std::pair<int,int>> empty_cells(const Grid& grid) {
    std::vector<std::pair<int,int>> v;
    for (int r=0;r<SIZE;++r)
        for (int c=0;c<SIZE;++c)
            if (grid[r][c]==0) v.emplace_back(r,c);
    return v;
}

Grid add_random_tile(Grid grid) {
    auto e = empty_cells(grid);
    if (e.empty()) return grid;
    auto [r,c] = e[random_int((int)e.size())];
    grid[r][c] = random_tile_value();
    return grid;
}

bool can_move(const Grid& grid) {
    if (!empty_cells(grid).empty()) return true;
    for (int r=0;r<SIZE;++r)
        for (int c=0;c<SIZE;++c) {
            if (r+1<SIZE && grid[r][c]==grid[r+1][c]) return true;
            if (c+1<SIZE && grid[r][c]==grid[r][c+1]) return true;
        }
    return false;
}

std::array<int,SIZE> compress_and_merge(const std::array<int,SIZE>& line, int& score_gain) {
    std::array<int,SIZE> res{};
    std::vector<int> vals;
    for (int v: line) if (v!=0) vals.push_back(v);
    int idx = SIZE-1;
    for (int i=(int)vals.size()-1;i>=0;--i) {
        if (i>0 && vals[i]==vals[i-1]) {
            res[idx--] = vals[i]*2;
            score_gain += vals[i]*2;
            --i;
        } else res[idx--] = vals[i];
    }
    return res;
}

Grid rotate_clockwise(const Grid& g) {
    Grid r{};
    for (int i=0;i<SIZE;++i)
        for (int j=0;j<SIZE;++j)
            r[j][SIZE-1-i]=g[i][j];
    return r;
}
Grid rotate_counterclockwise(const Grid& g) {
    Grid r{};
    for (int i=0;i<SIZE;++i)
        for (int j=0;j<SIZE;++j)
            r[SIZE-1-j][i]=g[i][j];
    return r;
}

std::pair<Grid,int> move_right(const Grid& grid) {
    Grid ng{};
    int score_gain=0;
    for (int r=0;r<SIZE;++r)
        ng[r] = compress_and_merge(grid[r],score_gain);
    return {ng,score_gain};
}

std::pair<Grid,int> move_left(const Grid& grid) {
    Grid ng{};
    int score_gain=0;
    for (int r=0;r<SIZE;++r){
        auto rev=grid[r];
        std::reverse(rev.begin(),rev.end());
        auto merged=compress_and_merge(rev,score_gain);
        std::reverse(merged.begin(),merged.end());
        ng[r]=merged;
    }
    return {ng,score_gain};
}

std::pair<Grid,int> move_up(const Grid& grid){
    Grid rot = rotate_counterclockwise(grid);
    auto [g,s] = move_right(rot);
    return {rotate_clockwise(g), s};
}

std::pair<Grid,int> move_down(const Grid& grid){
    Grid rot = rotate_clockwise(grid);
    auto [g,s] = move_right(rot);
    return {rotate_counterclockwise(g), s};
}

// ---------------------------------------------------------
// Rendering
// ---------------------------------------------------------
Color tile_color(int val) {
    switch (val) {
        case 0: return LIGHTGRAY;
        case 2: return Color{238,228,218,255};
        case 4: return Color{237,224,200,255};
        case 8: return Color{242,177,121,255};
        case 16: return Color{245,149,99,255};
        case 32: return Color{246,124,95,255};
        case 64: return Color{246,94,59,255};
        case 128: return Color{237,207,114,255};
        case 256: return Color{237,204,97,255};
        case 512: return Color{237,200,80,255};
        case 1024: return Color{237,197,63,255};
        case 2048: return Color{237,194,46,255};
        default: return DARKGRAY;
    }
}

void draw_tile(int r,int c,int val){
    int x = OFFSET + c*(TILE_SIZE+GAP);
    int y = OFFSET + r*(TILE_SIZE+GAP);
    DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, tile_color(val));
    DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, BLACK);
    if(val!=0)
        DrawText(TextFormat("%d", val), x+TILE_SIZE/3, y+TILE_SIZE/3, 32, BLACK);
}

void draw_game(const GameState& s){
    ClearBackground(RAYWHITE);
    for(int r=0;r<SIZE;++r)
        for(int c=0;c<SIZE;++c)
            draw_tile(r,c,s.grid[r][c]);

    DrawText(TextFormat("Score: %d", s.score), 40, 20, 24, BLACK);

    if(s.win)
        DrawText("🎉 YOU WIN! Press R to restart", 100, 650, 24, RED);
    else if(s.gameOver)
        DrawText("Game Over! Press R to restart", 120, 650, 24, RED);
}

// ---------------------------------------------------------
// Logic
// ---------------------------------------------------------
void handle_move(GameState& s, int key){
    if(s.gameOver || s.win) return;
    Grid old = s.grid;
    int gain=0;
    switch(key){
        case KEY_A: case KEY_LEFT: std::tie(s.grid,gain)=move_left(s.grid); break;
        case KEY_D: case KEY_RIGHT: std::tie(s.grid,gain)=move_right(s.grid); break;
        case KEY_W: case KEY_UP: std::tie(s.grid,gain)=move_up(s.grid); break;
        case KEY_S: case KEY_DOWN: std::tie(s.grid,gain)=move_down(s.grid); break;
        default: return;
    }
    if(s.grid!=old){
        s.grid = add_random_tile(s.grid);
        s.score += gain;
    }
    for(auto& row:s.grid)
        for(int v:row)
            if(v>=TARGET) s.win=true;
    if(!can_move(s.grid)) s.gameOver=true;
}

void restart_game(GameState& s){
    s.grid=new_grid();
    s.grid=add_random_tile(add_random_tile(s.grid));
    s.score=0;
    s.gameOver=false;
    s.win=false;
}

// ---------------------------------------------------------
// Main
// ---------------------------------------------------------
int main(){
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "2048 Game (Raylib)");
    SetTargetFPS(60);

    GameState state;
    restart_game(state);

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_R)) restart_game(state);
        if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) handle_move(state, KEY_A);
        if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) handle_move(state, KEY_D);
        if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) handle_move(state, KEY_W);
        if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) handle_move(state, KEY_S);

        BeginDrawing();
        draw_game(state);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
