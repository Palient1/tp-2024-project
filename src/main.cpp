#include <SFML/Graphics.hpp>
#include "../include/Animator.h"
#include "../include/TileMap.h"
#include "../include/Entity.h"
#include "../include/EntityMovement.h"


// Tiles set
const uint8_t level[] =
        {
                27, 21, 21, 21, 21, 21, 21, 21, 21, 28, 27, 21, 21, 28, 18, 18,
                19, 23, 23, 23, 23, 23, 23, 24, 23, 20, 22, 25, 26, 20, 28, 18,
                19, 23, 24, 26, 24, 23, 25, 24, 26, 26, 26, 26, 26, 26, 17, 18,
                19, 23, 24, 24, 23, 26, 26, 26, 26, 14, 16, 23, 23, 24, 17, 18,
                19, 23, 23, 0, 26, 26, 26, 23, 24, 17, 19, 23, 23, 25, 17, 18,
                19, 24, 23, 25, 26, 24, 25, 25, 23, 17, 19, 23, 23, 23, 17, 18,
                19, 23, 23, 24, 26, 23, 25, 23, 25, 17, 19, 23, 23, 23, 17, 18,
                29, 15, 15, 15, 15, 15, 15, 15, 15, 30, 29, 15, 15, 15, 30, 18
        };

int main() {
  // Create the window
  sf::RenderWindow window(sf::VideoMode(512 , 256), "Magictorio");

  // Time variables
  sf::Clock clock;
  sf::Time sfTime;
  float time;

    // Creates hero
  Entity hero;
  bool isRunning = false;
  if (!hero.SetImage("HeroMovement.png")) {
    return -1;
  }
  sf::Vector2f heroSize = sf::Vector2f(16, 16);
  hero.GetSprite().setPosition(100, 100);
  hero.GetSprite().setOrigin(heroSize.x / 2, heroSize.y / 2);
  Animator heroAnim = Animator(hero.GetSprite(), hero.GetTexture());
  SetEntityAnimations(heroAnim, heroSize);

  // Creates barrier
  Barrier barrier;
  if (!barrier.SetTexture()) {
    return -1;
  }

  // Creates the map
  TileMap map;
  if (!map.load("mainTiles.png", sf::Vector2u(32, 32), level, 16, 9, barrier))
    return -1;

  // Game loop
  while (window.isOpen())
  {
    // Clock reset
    sfTime = clock.restart();
    time = sfTime.asMilliseconds();
    time /= 9;

    // Hero movement
    HandleMovement(hero, isRunning, time);

    // Events
    sf::Event event;
    while (window.pollEvent(event))
    {
      HandleEvents(event, isRunning, window);
    }

    if (isRunning) {
      heroAnim.SwitchAnimation(AnimationName::Run);
    } else {
      heroAnim.SwitchAnimation(AnimationName::Idle);
    }

    heroAnim.Update(sfTime);

    // draw the map
    window.clear();
    window.draw(map);
    window.draw(barrier);
    window.draw(hero.GetSprite());
    window.display();
  }

  return 0;
}