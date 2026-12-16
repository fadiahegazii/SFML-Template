#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>
#include <SFML/Audio.hpp>
#include <iomanip>
using namespace std;
using namespace sf;



int main()

{

	RenderWindow window = { VideoMode(1600, 600),"marioo" };

	Event event;

	int i = 0;
	Texture t;
	t.loadFromFile("mario_right.png");

	Texture f;
	f.loadFromFile("look_right.png");

	Texture s;
	s.loadFromFile("mario_left.png");

	Texture princess;
	princess.loadFromFile("princess_walk.png");

	Texture princess_left;
	princess_left.loadFromFile("princess_walk2.png");


	Sprite mario;
	mario.setTexture(f);
	mario.setScale(0.8, 0.8);
	mario.setTextureRect(IntRect(0, 0, 113, 108));
	mario.setPosition(0, 585);

	Texture sk;
	sk.loadFromFile("sky.png");
	Sprite sky;
	sky.setTexture(sk);
	sky.setScale(1600, 600);

	Texture g;
	g.loadFromFile("stage_elements2.png");
	Sprite stage;
	stage.setTexture(g);
	stage.setScale(1, 1);
	//stage.setOrigin(1910 / 2.f, 134 / 2.f);
	stage.setPosition(0, 360);

	Texture b;
	b.loadFromFile("block.png");
	Sprite block;
	block.setTexture(b);
	block.setScale(1, 1);
	block.setPosition(65, 504);

	Texture b2;
	b2.loadFromFile("block.png");
	Sprite block2;
	block2.setTexture(b);
	block2.setScale(2, 1);
	block2.setPosition(100, 440);

	Texture b3;
	b3.loadFromFile("princess_block.png");
	Sprite princessblock;
	princessblock.setTexture(b3);
	princessblock.setScale(1, 1);
	princessblock.setPosition(230, 440);

	//View view(FloatRect(0, 0, 900, 400));
	Clock clock;
	float velocityY = 0.f;
	const float gravity = 1600.f;
	const float jumpSpeed = 500.f;
	float groundY = 585.f;
	bool onGround = false;

	FloatRect gap(640, 550, 5, 150);

	while (window.isOpen())

	{
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)

				window.close();

			if (event.type == Event::KeyPressed) {
				if (event.key.code == Keyboard::Up && onGround)
				{
					velocityY = -jumpSpeed;
					onGround = false;
				}
			}
		}

		if (Keyboard::isKeyPressed(Keyboard::Right)) {
			mario.setTexture(t);
			i++;
			i = i % 3;
			mario.setTextureRect(IntRect(i * 113, 0, 113, 108));
			mario.move(0.1, 0);
		}

		else if (Keyboard::isKeyPressed(Keyboard::Left)) {
			mario.setTexture(s);
			i++;
			i = i % 3;
			mario.setTextureRect(IntRect(i * 113, 0, 113, 108));
			mario.move(-0.1, 0);
		}

		

		float dt = clock.restart().asSeconds();

		velocityY += gravity * dt;
		mario.move(0.f, velocityY * dt);

		bool inGap = mario.getGlobalBounds().intersects(gap);

		if (inGap) {
			groundY = 950;
		}
		else {
			groundY = 585;
		}

		if (mario.getPosition().y >= 650) {
			mario.setPosition(0, 585);
			velocityY = 0;
		}

		FloatRect b = mario.getGlobalBounds();
		float bottom = b.top + b.height;
		if (bottom >= groundY)
		{
			mario.move(0.f, groundY - bottom);
			velocityY = 0.f;
			onGround = true;
		}

		if (mario.getGlobalBounds().intersects(block.getGlobalBounds()) && velocityY >= 0) {
			float marioFeet = mario.getGlobalBounds().top + mario.getGlobalBounds().height;
			float blockTop = block.getGlobalBounds().top - 50;
			if (marioFeet <= block.getGlobalBounds().top)
			mario.setPosition(mario.getPosition().x, blockTop);
			onGround = true;
			velocityY = 0.f;
		}

		if (mario.getGlobalBounds().intersects(block2.getGlobalBounds()) && velocityY >= 0) {
			float marioFeet = mario.getGlobalBounds().top + mario.getGlobalBounds().height;
			float blockTop = block2.getGlobalBounds().top - 50;
			if (marioFeet <= block2.getGlobalBounds().top)
				mario.setPosition(mario.getPosition().x, blockTop);
			onGround = true;
			velocityY = 0.f;
		}

		if (mario.getGlobalBounds().intersects(princessblock.getGlobalBounds()) && velocityY >= 0) {
			float marioFeet = mario.getGlobalBounds().top + mario.getGlobalBounds().height;
			float blockTop = princessblock.getGlobalBounds().top - 50;
			if (marioFeet <= princessblock.getGlobalBounds().top)
				mario.setPosition(mario.getPosition().x, blockTop);
			onGround = true;
			velocityY = 0.f;
			mario.setTexture(princess);
			mario.setScale(0.7, 0.7);
			if (Keyboard::isKeyPressed(Keyboard::Left)) {
				mario.setTexture(princess_left);
				mario.setScale(0.7, 0.7);
			}

		}



		
		//Vector2f marioview = mario.getPosition();
		//view.setCenter(mario.getPosition().x, mario.getPosition().y);

		window.clear();
		//window.setView(view);
		window.draw(sky);
		window.draw(stage);
		window.draw(mario);
		window.draw(block);
		window.draw(block2);
		window.draw(princessblock);
		window.display();

	}

	return 0;

}
