#pragma once

#include <cstdint>
#include <random>
#include <vector>
#include <mutex>
#include <iostream>

#include "Snowflake.hpp"

// take a center, width, height, num
// populate num snowflakes around the center with random position within rectangle
// vary location, size, opacity, and drift/sd

static int FLAKE_SIZE_MIN = 1;
static int FLAKE_SIZE_MAX = 3;


class Spawner {
private:
    std::vector<Snowflake>& flakes_;
    std::mutex& flakes_mtx_;
    std::random_device rd_;
    std::mt19937 gen_;
    int centerx_;
    int centery_;
    int width_;
    int height_;
    uint16_t num_;

public:
    Spawner(std::vector<Snowflake>& flakes, std::mutex& flakes_mtx, int centerx, int centery, int width, int height, uint16_t num)
        : rd_{}, gen_{rd_()}, flakes_(flakes), flakes_mtx_(flakes_mtx), centerx_(centerx), 
        centery_(centery), width_(width), height_(height), num_(num)
    {
    }

    void spawn_batch() {
        uint16_t iterations = num_;

        std::uniform_real_distribution<> d{-1.0, 1.0}; 
        std::uniform_int_distribution<> size_dist{FLAKE_SIZE_MIN, FLAKE_SIZE_MAX};

        // make sure multiple threads can't push to flakes vector
        const std::lock_guard<std::mutex> lock(flakes_mtx_);   

        while (iterations--) {
            int x = centerx_ + (int)((d(gen_) * width_) / 2);
            int y = centery_ + (int)((d(gen_) * height_) / 2);
            
            int size = size_dist(gen_);

            int velx = 0;
            int vely = size * 15;

            int driftx = 2 * (int)d(gen_);             
            int sdx = std::abs(static_cast<int>(3 * d(gen_)));             

            Snowflake f (
                x, y, velx, vely, size, 100, driftx, sdx
            );

            flakes_.push_back(f);
        }

        std::cout << "Flakes size is: " << flakes_.size() << std::endl;

    }

};
