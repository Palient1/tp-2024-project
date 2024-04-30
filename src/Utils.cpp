#include "../include/Utils.h"
#include <iostream>

sf::Vector2f heroSize = sf::Vector2f(16, 16);
std::list<Animation> allAnimations;

void SetInitialPosition(Entity& entity) {
  entity.sprite.setPosition(110, 140);
  entity.sprite.setOrigin(heroSize.x / 2, heroSize.y / 2);
}

void HandleEvents(sf::Event& event, MovementAnalyzer& moveA, bool& isRunning,
                  sf::RenderWindow& window, Storage& storage) {
  if (event.type == sf::Event::Closed) {
    window.close();
  }

  // INVENTORY
  if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::E) {
    storage.ChangeVisibility();
  }
  if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::I) {
    storage.AddItem(ItemName::IronOre, 1);
    std::cout << ' ';
  }
  if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::L) {
    storage.AddItem(ItemName::Wood, 1);
  }

  // HERO MOVEMENT
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::A) {
    isRunning = false;
    moveA.ResetX();
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::D) {
    isRunning = false;
    moveA.ResetX();
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::W) {
    isRunning = false;
    moveA.ResetY();
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::S) {
    isRunning = false;
    moveA.ResetY();
  }
}


void HandleMovement(MovementAnalyzer& moveA, bool& isRunning, const float& time,
                    MapInteraction& mapI, const TileMap& map) {

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
    isRunning = true;
    moveA.Move({-1.f, 0.f}, time);
    mapI.Update(moveA, map);
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
    isRunning = true;
    moveA.Move({1.f, 0.f}, time);
    mapI.Update(moveA, map);
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
    isRunning = true;
    moveA.Move({0.f, -0.7f}, time);
    mapI.Update(moveA, map);
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
    isRunning = true;
    moveA.Move({0.f, 0.7f}, time);
    mapI.Update(moveA, map);
  }
}

void SetAnimations() {
  allAnimations.emplace_back(AnimationName::Idle, "HeroMovement.png", sf::milliseconds(750), true);
  allAnimations.emplace_back(AnimationName::Run, "HeroMovement.png", sf::milliseconds(500), true);
  auto it = allAnimations.begin();
  it->AddFrames(sf::Vector2f(0, 0), heroSize, 6, 1);
  std::advance(it, 1);
  it->AddFrames(sf::Vector2f(0, 16), heroSize, 6, 1);
}