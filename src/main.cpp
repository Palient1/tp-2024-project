#include <SFML/Graphics.hpp>
#include "../include/Animator.h"
#include "../include/TileMap.h"
#include "../include/Utils.h"
#include "../include/Storage.h"
#include <iostream>
#include <unistd.h>

const sf::Vector2f topLeftCoord = {256, 160};

int main() {

  sf::VideoMode desktop = sf::VideoMode::getFullscreenModes()[4];

  // Create the window
  sf::RenderWindow window;

  // Display the list of all the video modes available for fullscreen


  // Create a window with the same pixel depth as the desktop

  //window.create(sf::VideoMode(desktop.width, desktop.height,
  //                            desktop.bitsPerPixel), "Magictorio");
  window.create(sf::VideoMode(1920, 1080), "Magictorio");
  window.setFramerateLimit(60);
  sf::View camera;

  //camera.reset(sf::FloatRect(0,0, 1920, 1080));

  RenderObject background("Background.png", sf::IntRect(0, 0, 1920, 1080), sf::Vector2f(0,1080));
  RenderObject playButton("PlayButton.png", sf::IntRect(0, 0, 642, 122), sf::Vector2f(639, 618));
  RenderObject test("ExitButton.png", sf::IntRect(0, 0, 642, 122), sf::Vector2f(639, 496));


  // Menu loop
  bool playPressed = false;
  while (!playPressed && window.isOpen()) {
    // Events
    sf::Event event;
    while (window.pollEvent(event)) {
      HandleEventsBeforeGame(event, window, playPressed, playButton);
    }
    window.clear();
    window.draw(background.GetSprite());
    window.draw(playButton.GetSprite());
    //window.draw(test.GetSprite());

    //std::cout << playButton.GetSprite().getGlobalBounds().left << '\n';
    //std::cout << playButton.GetSprite().getGlobalBounds().top << '\n';
    //std::cout << playButton.GetSprite().getGlobalBounds().width << '\n';
    //std::cout << playButton.GetSprite().getGlobalBounds().height << '\n';

    //window.setView(camera);
    window.display();
  }

  camera.reset(sf::FloatRect(0,0, 576, 324));

  // Time variables
  sf::Clock clock;
  sf::Time sfTime;
  float time;

  SetAnimations();


  Storage inventory("Inventory.png", sf::Vector2u(6, 4),
                    sf::IntRect(0,0, 203, 137),
                    topLeftCoord + sf::Vector2f(-170, 92));

  RenderObject tree1("Tree1.png", sf::IntRect(0, 0, 32, 64), topLeftCoord + sf::Vector2f(50, 80));
  RenderObject tree2("Tree2.png", sf::IntRect(0, 0, 32, 64), topLeftCoord + sf::Vector2f(200, 200));
  RenderObject tree3("Tree1.png", sf::IntRect(0, 0, 32, 64), topLeftCoord + sf::Vector2f(370, 150));

  RenderObject ironOre1("IronOre1.png", sf::IntRect(0,0, 32, 32), topLeftCoord + sf::Vector2f(80, 100));
  RenderObject ironOre2("IronOre2.png", sf::IntRect(0,0, 64, 64), topLeftCoord + sf::Vector2f(240, 70));

  // Creates hero
  Entity hero;
  MapInteraction heroMapI;
  MovementAnalyzer heroMoveA(hero, camera, inventory);
  bool isRunning = false;
  if (!hero.SetTexture("HeroMovement.png")) {
    return -1;
  }
  SetInitialPosition(heroMoveA, topLeftCoord);
  Animator heroAnim = Animator(allAnimations);
  camera.setCenter(hero.GetSprite().getPosition());

  // Creates barrier
  Barrier barrier;
  if (!barrier.SetTexture()) {
    return -1;
  }

  // Creates the map
  TileMap map;
  if (!map.load("mainTiles.png", 31, 18, barrier))
    return -1;


  // Game loop
  while (window.isOpen()) {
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
    //window.draw(test_text);
    window.setView(camera);
    window.display();
  }

  return 0;
}