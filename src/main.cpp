#include <SFML/Graphics.hpp>
#include "../include/Animator.h"
#include "../include/TileMap.h"
#include "../include/Utils.h"
#include "../include/AllMapObjects.h"
#include "../include/MapObjectInteraction.h"
#include "../include/Storage.h"
#include <iostream>
#include <unistd.h>

const sf::Vector2f topLeftCoord = {256, 160};

int main() {

  sf::VideoMode desktop = sf::VideoMode::getFullscreenModes()[4];

  // Create the window
  sf::RenderWindow window;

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


  // Creates hero
  Entity hero;
  MovementAnalyzer heroMoveA(hero, camera, inventory);
  MapInteraction heroMapI(heroMoveA);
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

  AllMapObjects allMapObjects(map);

  Collision collision(heroMoveA);
  MapObjectInteraction mapObjectInteraction(heroMoveA, allMapObjects);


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

    allMapObjects.Draw(window);
    mapObjectInteraction.Update();

    if (inventory.IsShown()) {
      inventory.Draw(window);
    }
    //window.draw(test_text);
    window.setView(camera);
    window.display();
  }

  return 0;
}