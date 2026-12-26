#pragma once

#include <cstdint>
#include <random>
#include <vector>

#include "Snowflake.hpp"

static std::int16_t DRIFT_UPDATE_FREQ = 20;

class Scene {
private:
    std::vector<Snowflake>& flakes_;
    std::random_device rd_;
    std::mt19937 gen_;

    std::int16_t scene_h_;
    std::int16_t scene_w_;

    std::int16_t fps_;

    std::int16_t iteration_ = 0;
    



public:
    Scene(std::vector<Snowflake>& flakes, std::int16_t scene_h, std::int16_t scene_w, std::int16_t fps)
        : flakes_(flakes), scene_h_(scene_h), scene_w_(scene_w), fps_(fps), rd_{}, gen_{rd_()}
    { 
    }

    void update() {
        for (auto& flake : flakes_) {
            if (iteration_ == DRIFT_UPDATE_FREQ) {
                // purposeful narrowing conversion
                std::normal_distribution<double> dist(flake.get_driftx(), flake.get_sdx());

                // TODO: fix update rule so drift is better
                flake.update_velx(
                    static_cast<std::int16_t>(std::lround(dist(gen_)))
                );

                iteration_ = 0;
            }

            std::int16_t new_x { flake.update_x(fps_) };
            std::int16_t new_y { flake.update_y(fps_) };

            if (new_x > scene_w_ * 1.5 || new_x < scene_w_ * -0.5 
                || new_y > scene_h_ * 1.5 || new_y < scene_h_ * -0.5)
            {
                flake.kill();    
            }

            iteration_++;
        }

        std::erase_if(flakes_, [&](const Snowflake& flake) {
            return flake.get_dead();
        });
    }
};
