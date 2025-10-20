#pragma once

#include <vector>

struct block{
    int x;
    int y;
    bool alive;

    block();
    block(int x, int y, bool isAlive=false);
};

struct Automaty{
    std::vector<std::vector<block>> pole;

    bool initialised = false;
    int px=0;
    int py=0;
    int cell_w=0;
    int cell_h=0;
    int x_start = 0;
    int x_end = 0;
    int y_start = 0;
    int y_end = 0;
    int cell_size=0;

    Automaty();

    void init(int x_size, int y_size, bool all_random, int SCREEN_HEIGHT, int SCREEN_WIDTH);
    void visualise();
    void simulate_curr_state();
};