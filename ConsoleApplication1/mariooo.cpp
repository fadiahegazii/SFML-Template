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

	int i = 0, j = 0;

	Clock coinclock;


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
	Texture clo;
	clo.loadFromFile("cloud.png");

	Sprite cloud;
	cloud.setTexture(clo);
	cloud.setPosition(400, 100);
	cloud.setScale(2.5, 2);
	Sprite cloud2;
	cloud2.setTexture(clo);
	cloud2.setPosition(100, 50);
	cloud2.setScale(4, 2);
	Sprite cloud3;
	cloud3.setTexture(clo);
	cloud3.setPosition(600, 150);
	cloud3.setScale(3, 2);
	Sprite cloud6;
	cloud6.setTexture(clo);
	cloud6.setPosition(1400, 150);
	cloud6.setScale(3, 2);
	Sprite cloud5;
	cloud5.setTexture(clo);
	cloud5.setPosition(800, 50);
	cloud5.setScale(3, 2);
	Sprite cloud4;
	cloud4.setTexture(clo);
	cloud4.setPosition(1000, 50);
	cloud4.setScale(2.5, 2.5);
	Sprite cloud1;
	cloud1.setTexture(clo);
	cloud1.setPosition(1200, 150);
	cloud1.setScale(2.5, 2);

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
	g.loadFromFile("stage_elements22.png");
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


	vector<Sprite> coins;
	vector<bool> coincollected;

	Texture co;
	co.loadFromFile("coin_animation.png");

	Sprite coin;
	coin.setTexture(co);
	coin.setScale(0.8, 0.8);
	coin.setPosition(250, 470);
	coins.push_back(coin);
	coincollected.push_back(false);
	Sprite coin2;
	coin2.setTexture(co);
	coin2.setScale(0.8, 0.8);
	coin2.setPosition(100, 410);
	coins.push_back(coin2);
	coincollected.push_back(false);

	//View view(FloatRect(0, 0, 900, 400));
	
	Clock clock;
	float velocityY = 0.f;
	const float gravity = 1600.f;
	const float jumpSpeed = 500.f;
	float groundY = 585.f;
	bool onGround = false;

	FloatRect gap(620, 530, 50, 200);

	Music bgsound;
	bgsound.setLoop(true);
	bgsound.setVolume(40);
	bgsound.openFromFile("mariomusic.mp3");
	bgsound.play();

	SoundBuffer m;
	m.loadFromFile("mariojump.mp3");
	Sound jump;
	jump.setBuffer(m);
	jump.setVolume(25);

	SoundBuffer ci;
	ci.loadFromFile("mario_coin_sound.mp3");
	Sound coinCollection;
	coinCollection.setBuffer(ci);
	coinCollection.setVolume(30);

	SoundBuffer d;
	d.loadFromFile("mariodeath.mp3");
	Sound death;
	death.setBuffer(d);
	death.setVolume(50);

	Texture pyblock;
	pyblock.loadFromFile("pyblock.png");


	bool dead = false;

	vector<Sprite> pyramid;
	int rows = 4;
	int groundX = 608;
	int grounddY = 569;
	int tile = 16;

	for (int r = 0; r < rows; r++) {
		int blocksPerRow = 2 + r;
		for (int c = 0; c < blocksPerRow; c++) {
			Sprite tilee;
			tilee.setTexture(pyblock);
			int x = groundX - c * tile;
			int y = grounddY - (rows - r) * tile;
			tilee.setPosition(x, y);
			pyramid.push_back(tilee);
		}
	}

	vector<Sprite> pyramid2;
	int groundX2 = 658;
	int grounddY2 = 569;

	for (int r = 0; r < rows; r++) {
		int blocksPerRow = 2 + r;
		for (int c = 0; c < blocksPerRow; c++) {
			Sprite tilee;
			tilee.setTexture(pyblock);
			int x = groundX2 + c * tile;
			int y = grounddY2 - (rows - r) * tile;
			tilee.setPosition(x, y);
			pyramid2.push_back(tilee);
		}
	}

	vector<Sprite> pyramid3;
	int rows3 = 8;
	int groundX3 = 1200;
	int grounddY3 = 503;

	for (int r = 0; r < rows3; r++) {
		int blocksPerRow = 2 + r;
		for (int c = 0; c < blocksPerRow; c++) {
			Sprite tilee;
			tilee.setTexture(pyblock);
			int x = groundX3 - c * tile;
			int y = grounddY3 - (rows - r) * tile;
			tilee.setPosition(x, y);
			pyramid3.push_back(tilee);
		}
	}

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
					jump.play();
				}
			}
		}

		if (Keyboard::isKeyPressed(Keyboard::Right)) {
			mario.setTexture(t);
			i++;
			i = i % 3;
			mario.setTextureRect(IntRect(i * 113, 0, 113, 108));
			mario.move(0.1, 0);

			FloatRect marioRect = mario.getGlobalBounds();
			marioRect.left += 15;
			marioRect.height -= 15;
			marioRect.width -= 30;
			for (int k = 0; k < pyramid.size(); k++) {
				if (marioRect.intersects(pyramid[k].getGlobalBounds())) {
					mario.move(-0.1, 0);
					break;
				}
			}
		}

		else if (Keyboard::isKeyPressed(Keyboard::Left)) {
			mario.setTexture(s);
			i++;
			i = i % 3;
			mario.setTextureRect(IntRect(i * 113, 0, 113, 108));
			mario.move(-0.1, 0);

			FloatRect marioRect = mario.getGlobalBounds();
			marioRect.left += 15;
			marioRect.height -= 15;
			marioRect.width -= 30;
			for (int k = 0; k < pyramid.size(); k++) {
				if (marioRect.intersects(pyramid[k].getGlobalBounds())) {
					mario.move(0.1, 0);
					break;
				}
			}
		}

		if (coinclock.getElapsedTime().asSeconds() >= 0.1f) {
			j++;
			j = j % 9;
			for (int k = 0; k < coins.size(); k++) {
				coins[k].setTextureRect(IntRect(j * 26, 0, 26, 24));
			}
			coinclock.restart();
		}
		float dt = clock.restart().asSeconds();

		velocityY += gravity * dt;
		mario.move(0.f, velocityY * dt);

		FloatRect marioRect = mario.getGlobalBounds();
		marioRect.left += 15;
		marioRect.height -= 15;
		marioRect.width -= 30;

		bool inGap = marioRect.intersects(gap);

		if (inGap) {
			groundY = 950;
			if (!dead) {
				dead = true;
				death.play();
			}
		}
		else {
			groundY = 585;
		}

		if (mario.getPosition().y >= 650) {
			mario.setPosition(0, 585);
			velocityY = 0;
			dead = false;
		}
		
		FloatRect bo = mario.getGlobalBounds();
		float bottom = bo.top + bo.height;
		if (bottom >= groundY)
		{
			mario.move(0.f, groundY - bottom);
			velocityY = 0.f;
			onGround = true;
		}

		if (marioRect.intersects(block.getGlobalBounds()) && velocityY >= 0) {
			float marioFeet = marioRect.top + marioRect.height;
			float blockTop = block.getGlobalBounds().top - 50;
			if (marioFeet <= block.getGlobalBounds().top)
			mario.setPosition(mario.getPosition().x, blockTop);
			onGround = true;
			velocityY = 0.f;
		}

		if (marioRect.intersects(block2.getGlobalBounds()) && velocityY >= 0) {
			float marioFeet = marioRect.top + marioRect.height;
			float blockTop = block2.getGlobalBounds().top - 50;
			if (marioFeet <= block2.getGlobalBounds().top)
				mario.setPosition(mario.getPosition().x, blockTop);
			onGround = true;
			velocityY = 0.f;
		}

		if (marioRect.intersects(princessblock.getGlobalBounds()) && velocityY >= 0) {
			float marioFeet = marioRect.top + marioRect.height;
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

		for (int k = 0; k < coins.size(); k++) {
			if (!coincollected[k] && marioRect.intersects(coins[k].getGlobalBounds())) {
				coincollected[k] = true;
				coinCollection.play();
			}
		}
		if (!inGap) {
			for (int k = 0; k < pyramid.size(); k++) {
				if (marioRect.intersects(pyramid[k].getGlobalBounds()) && velocityY >= 0) {
					float marioFeet = marioRect.top + marioRect.height;
					if (marioFeet <= pyramid[k].getGlobalBounds().top)
						mario.setPosition(mario.getPosition().x, pyramid[k].getGlobalBounds().top - marioRect.height);
					onGround = true;
					velocityY = 0.f;
				}
			}
		}

		if (!inGap) {
			for (int k = 0; k < pyramid2.size(); k++) {
				if (marioRect.intersects(pyramid2[k].getGlobalBounds()) && velocityY >= 0) {
					float marioFeet = marioRect.top + marioRect.height;
					if (marioFeet <= pyramid2[k].getGlobalBounds().top)
						mario.setPosition(mario.getPosition().x, pyramid2[k].getGlobalBounds().top - marioRect.height);
					onGround = true;
					velocityY = 0.f;
				}
			}
		}

		for (int k = 0; k < pyramid3.size(); k++) {
			if (marioRect.intersects(pyramid3[k].getGlobalBounds()) && velocityY >= 0) {
				float marioFeet = marioRect.top + marioRect.height;
				if (marioFeet <= pyramid3[k].getGlobalBounds().top)
					mario.setPosition(mario.getPosition().x, pyramid3[k].getGlobalBounds().top - marioRect.height);
				onGround = true;
				velocityY = 0.f;
			}
		}



		
		//Vector2f marioview = mario.getPosition();
		//view.setCenter(mario.getPosition().x, mario.getPosition().y);

		window.clear();
		//window.setView(view);
		window.draw(sky);
		window.draw(stage);
		window.draw(mario);
		window.draw(cloud);
		window.draw(cloud1);
		window.draw(cloud2);
		window.draw(cloud3);
		window.draw(cloud4);
		window.draw(cloud5);
		window.draw(cloud6);
		for (int k = 0; k < coins.size(); k++)
		{
			if (!coincollected[k]) {
				window.draw(coins[k]);
			}
		}
		for (int k = 0; k < pyramid.size(); k++) {
			window.draw(pyramid[k]);
		}
		for (int k = 0; k < pyramid2.size(); k++) {
			window.draw(pyramid2[k]);
		}
		for (int k = 0; k < pyramid3.size(); k++) {
			window.draw(pyramid3[k]);
		}
		window.draw(block);
		window.draw(block2);
		window.draw(princessblock);
		window.display();

	}

	return 0;

}
