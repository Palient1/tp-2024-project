#include "../include/EntityMovement.h"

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

void SetEntityAnimations(Animator& animator, sf::Vector2f& entitySize) {

  Animation& idleAnim = animator.CreateAnimation(AnimationName::Idle, "HeroMovement.png", sf::milliseconds(750), true);
  Animation& runAnim = animator.CreateAnimation(AnimationName::Run, "HeroMovement.png", sf::milliseconds(500), true);
  idleAnim.AddFrames(sf::Vector2f(0, 0), entitySize, 6, 1);
  runAnim.AddFrames(sf::Vector2f(0, 16), entitySize, 6, 1);

}
