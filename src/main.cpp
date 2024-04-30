#include <SFML/Graphics.hpp>
#include "../include/Animator.h"
#include "../include/TileMap.h"
#include "../include/Utils.h"
#include "../include/Storage.h"


int main() {
  // Create the window
  sf::RenderWindow window(sf::VideoMode(512 , 256), "Magictorio");

  // Time variables
  sf::Clock clock;
  sf::Time sfTime;
  float time;

  SetAnimations();


  Storage inventory("Inventory.png", sf::Vector2u(6, 4),
                    sf::IntRect(0,0, 203, 137),
                    sf::Vector2f(5, 142));



  RenderObject tree1("Tree1.png", sf::IntRect(0, 0, 32, 64), sf::Vector2f(50, 80));
  RenderObject tree2("Tree2.png", sf::IntRect(0, 0, 32, 64), sf::Vector2f(200, 200));
  RenderObject tree3("Tree1.png", sf::IntRect(0, 0, 32, 64), sf::Vector2f(370, 150));

  RenderObject ironOre1("IronOre1.png", sf::IntRect(0,0, 32, 32), sf::Vector2f(80, 100));
  RenderObject ironOre2("IronOre2.png", sf::IntRect(0,0, 64, 64), sf::Vector2f(240, 70));

  // Creates hero
  Entity hero;
  MapInteraction heroMapI;
  MovementAnalyzer heroMoveA(hero);
  bool isRunning = false;
  if (!hero.SetTexture("HeroMovement.png")) {
    return -1;
  }
  SetInitialPosition(hero);
  Animator heroAnim = Animator(allAnimations);

  // Creates barrier
  Barrier barrier;
  if (!barrier.SetTexture()) {
    return -1;
  }

  // Creates the map
  TileMap map;
  if (!map.load("mainTiles.png", level, 16, 9, barrier))
    return -1;

  // Game loop
  while (window.isOpen())
  {
    // Clock reset
    sfTime = clock.restart();
    time = sfTime.asMilliseconds();
    time /= 9;

    // Hero movement
    HandleMovement(heroMoveA, isRunning, time, heroMapI, map);

    // Events
    sf::Event event;
    while (window.pollEvent(event))
    {
      HandleEvents(event, heroMoveA, isRunning, window, inventory);
    }

    if (isRunning) {
      heroAnim.SwitchAnimation(AnimationName::Run, hero);
    } else {
      heroAnim.SwitchAnimation(AnimationName::Idle, hero);
    }

    heroAnim.Update(sfTime, hero);

    // draw the map
    window.clear();
    window.draw(map);
    window.draw(hero.GetSprite());
    window.draw(tree1.GetSprite());
    window.draw(tree2.GetSprite());
    window.draw(tree3.GetSprite());
    window.draw(ironOre1.GetSprite());
    window.draw(ironOre2.GetSprite());
    if (inventory.IsShown()) {
      inventory.Draw(window);
    }
    window.display();
  }

  return 0;
}