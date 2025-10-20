#include "automat.h"
#include "raylib.h"
#include <cstdlib>

block::block()
{
    this->x = 0;
    this->y = 0;
    this->alive = false;
}

block::block(int x, int y, bool isAlive){
    this->x = x;
    this->y = y;
    this->alive = isAlive;
}

Automaty::Automaty(){
    this->pole.assign(1, std::vector<block>(1));
}

void Automaty::init(int x_size, int y_size, bool all_random, int SCREEN_HEIGHT, int SCREEN_WIDTH)
{
    this->pole.assign(x_size, std::vector<block>(y_size));

    if(all_random){
        for (int i = 0; i < x_size; ++i) {
            for (int j = 0; j < y_size; ++j) {
                bool alive = std::rand() % 2 == 0;
                pole[i][j] = block(i, j, alive);
            }
        }
    }
    else{
        for (int i = 0; i < x_size; ++i) {
            for (int j = 0; j < y_size; ++j) {
                pole[i][j] = block(i, j, false);
            }
        }
    }

     int toolbar_width = 250; //stała w programie
    int margin = 20; // żeby jakoś lepiej wyglądało

    int x_start, x_end, y_start, y_end;

    x_start = toolbar_width + margin;
    x_end = SCREEN_WIDTH - margin;
    y_start = margin;
    y_end = SCREEN_HEIGHT - margin;
    
    //pole do rysowania
    int board_width = x_end - x_start; 
    int board_height = y_end - y_start;

    int cols = x_size;
    int rows = y_size;

    if (cols == 0 || rows == 0) return; //plansza pusta

    int cell_w = board_width / cols;
    int cell_h = board_height / rows;
    int cell_size = (cell_w < cell_h) ? cell_w : cell_h;
    if (cell_size <= 0) return;

    //liczymy środek planszy
    int used_width = cell_size * cols;
    int used_height = cell_size * rows;
    int offset_x = x_start + (board_width - used_width) / 2;
    int offset_y = y_start + (board_height - used_height) / 2;

    this->px = px;
    this->py = py;
    this->cell_h = cell_h;
    this->cell_w = cell_w;
    this->x_start = x_start;
    this->x_end = x_end;
    this->y_start = y_start;
    this->y_end = y_end;
    this->cell_size = cell_size;

    this->initialised = true;
}

void Automaty::visualise()
{
    int cols = this->pole.size();
    int rows = (int)pole[0].size();
    int board_width = x_end - x_start;
    int board_height = y_end - y_start;

    int offset_x = x_start + (board_width - cell_size * cols) / 2;
    int offset_y = y_start + (board_height - cell_size * rows) / 2;

    //tło
    Color background = {30, 30, 30, 0};
    DrawRectangle(x_start - 4, y_start - 4, board_width + 8, board_height + 8, background);

    for (int i = 0; i < cols; ++i) {
        for (int j = 0; j < rows; ++j) {
            int px = offset_x + i * cell_size;
            int py = offset_y + j * cell_size;

            Color col = BLACK;

            if(pole[i][j].alive){
                col = WHITE;
            }


            DrawRectangle(px, py, cell_size, cell_size, col);

            //linia pomiędzy komórkami
            Color gridCol = { 100, 100, 100, 100 };
            DrawRectangleLines(px, py, cell_size, cell_size, gridCol);
        }
    }
}

void Automaty::simulate_curr_state(){
    //reguły - jak w conways game of life
    //1. jeżeli wokół komórki jest mniej niż 2 sąsiadów komórka umiera
    //2. jeżeli wokół komórki jest 2 lub 3 sąsiadów komórka żyje
    //3. jeżeli wokół komórki jest 3 sąsiadów komórka ożywa
    //4. jeżeli wokół komórki jest więcej niż 3 sąsiadów komórka umiera

    int cols_num = (int)this->pole.size();
    if (cols_num == 0) return;
    int rows_num = (int)this->pole[0].size();
    if (rows_num == 0) return;
    
    std::vector<std::vector<block>> next;
    next.assign(cols_num, std::vector<block>(rows_num));
    
    for (int x = 0; x < cols_num; ++x) {
        for (int y = 0; y < rows_num; ++y) {
            int live_neighbors = 0;
            
            
            //sprawdzamy 8 sąsiadów -> sąsiedztwo moore'a
            //zaokrąglamy szukane pole
            for (int dx = -1; dx <= 1; ++dx) {
                for (int dy = -1; dy <= 1; ++dy) {
                    if (dx == 0 && dy == 0) continue;
                    
                    int nx = x + dx;
                    int ny = y + dy;
                    
                    if (nx < 0) nx = cols_num - 1;
                    else if (nx >= cols_num) nx = 0;
                    if (ny < 0) ny = rows_num - 1;
                    else if (ny >= rows_num) ny = 0;
                    
                    if (this->pole[nx][ny].alive) ++live_neighbors;
                }
            }

            /*
            //sąsiedztwo von Neumann
            int left  = (x - 1 + cols_num) % cols_num;
            int right = (x + 1) % cols_num;
            int up    = (y - 1 + rows_num) % rows_num;
            int down  = (y + 1) % rows_num;

            if (this->pole[left][y].alive)  ++live_neighbors;
            if (this->pole[right][y].alive) ++live_neighbors;
            if (this->pole[x][up].alive)    ++live_neighbors;
            if (this->pole[x][down].alive)  ++live_neighbors;
            */
            
            bool currently_alive = this->pole[x][y].alive;
            bool next_alive = false;
            
            if (live_neighbors < 2) {
                next_alive = false;
            } else if (live_neighbors == 2) {
                next_alive = currently_alive;
            } else if (live_neighbors == 3) {
                next_alive = true;
            } else {
                next_alive = false;
            }


            next[x][y] = block(x, y, next_alive);
        }
    }

    this->pole.swap(next);
}
