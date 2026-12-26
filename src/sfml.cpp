#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <iostream>
#include <thread>

#include "Spawner.hpp"
#include "Scene.hpp"

static int FPS = 60;
static unsigned int WIDTH = 800;
static unsigned int HEIGHT = 600;

void draw_each(sf::RenderWindow& window, std::vector<Snowflake>& flakes) {
    for (auto& flake : flakes) {
        sf::CircleShape shape{ static_cast<float>(flake.get_size()) };
        sf::Vector2f pos(flake.get_posx(), flake.get_posy());
        shape.setPosition(pos);
	    shape.setFillColor( sf::Color::White );
        
        window.draw(shape);
    }
}

void spawn_few(Spawner& spawner, int num) {
    using namespace std::chrono_literals;
    std::this_thread::sleep_for(1000ms);
    while (num-- > 0) {
        spawner.spawn_batch();
        std::this_thread::sleep_for(5000ms);
    }
}

int main()
{
	sf::RenderWindow window( sf::VideoMode( { WIDTH, HEIGHT } ), "Snowflakes" );
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(FPS);

    /*
	sf::CircleShape shape( 100.f );
    sf::Vector2f pos{30.0, 30.0};
    shape.setPosition(pos);
	shape.setFillColor( sf::Color::Green );
    */

    Snowflake f (
        30, 30, 0, 100.f, 5, 100, 0, 30
    );

    std::vector<Snowflake> flakes {};
    Spawner spawner1(flakes, 50, 50, 50, 50, 10);
    Spawner spawner2(flakes, 150, 50, 50, 50, 10);

    /*
    std::jthread t1(spawn_few, std::ref(spawner1), 10);
    std::jthread t2(spawn_few, std::ref(spawner2), 10);
    */

    spawn_few(spawner1, 10);

    Scene scene(flakes, HEIGHT, WIDTH, FPS);

	while ( window.isOpen() )
	{
		while ( const std::optional event = window.pollEvent() )
		{
			if ( event->is<sf::Event::Closed>() )
				window.close();
		}

          

		window.clear();
        draw_each(window, flakes);
        scene.update();
        if (flakes.size() == 0) std::cout << "Size is zero" << std::endl;
        
		window.display();
	}
}
