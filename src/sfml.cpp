#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <cstdint>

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
        30, 30, 0, 30.f, 10, 100, 0, 0
    );

    std::vector<Snowflake> flakes { f };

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
        
		window.display();
	}
}
