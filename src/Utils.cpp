#include "../include/Utils.h"

sf::Vector2f heroSize = sf::Vector2f(16, 16);
std::list<Animation> allAnimations;


void SetInitialPosition(Entity& entity) {
  entity.GetSprite().setPosition(100, 100);
  entity.GetSprite().setOrigin(heroSize.x / 2, heroSize.y / 2);
}

void Move(Entity& entity, sf::Vector2f coordinates) {
  entity.GetSprite().move(coordinates.x, coordinates.y);
}

void Mirror(Entity& entity, bool direction) {

  if (direction == entity.GetDirection()) {
    return;
  }
  entity.GetSprite().scale(-1.f, 1.f);
  entity.GetDirection() = direction;
}

void HandleEvents(sf::Event& event, bool& isRunning, sf::RenderWindow& window) {
  if (event.type == sf::Event::Closed) {
    window.close();
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::A) {
    isRunning = false;
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::D) {
    isRunning = false;
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::W) {
    isRunning = false;
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::S) {
    isRunning = false;
  }
}


void HandleMovement(Entity& entity, bool& isRunning, float& time) {

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
    isRunning = true;
    Mirror(entity, false);
    Move(entity, sf::Vector2f (-1.f * time, 0.f));
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
    isRunning = true;
    Mirror(entity, true);
    Move(entity, sf::Vector2f (1.f * time, 0.f));
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
    isRunning = true;
    Move(entity, sf::Vector2f (0.f, -0.7f * time));
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
    isRunning = true;
    Move(entity, sf::Vector2f (0.f, 0.7f * time));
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