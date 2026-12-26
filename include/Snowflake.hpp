#pragma once

#include <cstdint>
#include <stdexcept>
#include <cmath>


// Pure dataclass
class Snowflake {
private:
    float posx_;
    float posy_;
    float velx_;
    float vely_;
    int size_;
    std::int16_t opacity_; // percentage 0-100

    std::int16_t driftx_; // horizontal drift mean in px
    std::int16_t sdx_; // horizontal drift sd in px

    bool dead_ = false;
public:
    Snowflake(float posx, float posy, float velx, float vely,
    int size, std::int16_t opacity, std::int16_t driftx, std::int16_t sdx)
        : posx_(posx), posy_(posy), velx_(velx), vely_(vely),
          size_(size), opacity_(opacity), driftx_(driftx), sdx_(sdx)
    { }

    std::int16_t update_y(std::int16_t fps) {
        if (fps <= 0) {
           throw std::out_of_range("Invalid fps"); 
        }

        posy_ += (vely_ / fps);
        return posy_;
    }

    std::int16_t update_x(std::int16_t fps) {
        if (fps <= 0) {
           throw std::out_of_range("Invalid fps"); 
        }

        posx_ += (velx_ / fps);
        return posx_;
    }

    void update_velx(std::int16_t val) { velx_ += val; };

    void kill() { dead_ = true; }

    std::int16_t get_posx() const { return std::lround(posx_); }
    std::int16_t get_posy() const { return std::lround(posy_); }
    int get_size() const { return size_; }
    std::int16_t get_driftx() const { return driftx_; }
    std::int16_t get_sdx() const { return sdx_; }
    bool get_dead() const { return dead_; }

};
