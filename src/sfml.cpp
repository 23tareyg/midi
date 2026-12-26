#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>

#include "Scene.hpp"

static int FPS = 60;

int main()
{
	sf::RenderWindow window( sf::VideoMode( { 800, 600 } ), "Snowflakes" );
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(FPS);

	sf::CircleShape shape( 100.f );
    sf::Vector2f pos{30.0, 30.0};
    shape.setPosition(pos);

	shape.setFillColor( sf::Color::Green );

	while ( window.isOpen() )
	{
		while ( const std::optional event = window.pollEvent() )
		{
			if ( event->is<sf::Event::Closed>() )
				window.close();
		}

		window.clear();
		window.draw( shape );
		window.display();
	}
}
