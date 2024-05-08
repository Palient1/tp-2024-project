#include "MovementAnalyzer.h"

// CONSTRUCTOR

MovementAnalyzer::MovementAnalyzer(Entity& entity, sf::View& camera, Storage& inventory) :
                                  entity(entity), camera(camera), inventory(inventory) {}

// PUBLIC METHODS

void MovementAnalyzer::MirrorX(const int& newDX) {
  if (newDX * direction.x > 0) {
    return;
  }
  if (newDX < 0) {
    entity.sprite.setScale(-1.f, 1.f);
  }
  if (newDX > 0) {
    entity.sprite.setScale(1.f, 1.f);
  }
  direction.x = newDX;
}

void MovementAnalyzer::Move(const sf::Vector2i& newDirection, float time) {
  int newDX = 0;
  switch (newDirection.x) {
    case 1: newDX = 1;
      break;
    case -1: newDX = -1;
      break;
    case 0: newDX = 0;
      break;
  }

  if (newDX != 0) { this->MirrorX(newDX); }

  switch (newDirection.y) {
    case 1: direction.y = 1;
      break;
    case -1: direction.y = -1;
      break;
    case 0: direction.y = 0;
      break;
  }

  // Moves hero, camera and his inventory
  if (direction == sf::Vector2i(1, 1) ||
      direction == sf::Vector2i(-1, -1)) {
    entity.sprite.move(newDirection.x * time / 1.414, newDirection.y * time/ 1.414);
    camera.move(newDirection.x * time / 1.414, newDirection.y * time / 1.414);
    inventory.SetCoordinates(entity.sprite.getPosition() - sf::Vector2f(280, 18),
                             sf::Vector2f(newDirection.x, newDirection.y) * time / 1.414f);
  } else {
    entity.sprite.move(newDirection.x * time, newDirection.y * time);
    camera.move(newDirection.x * time, newDirection.y * time);
    inventory.SetCoordinates(entity.sprite.getPosition() - sf::Vector2f(280, 18),
                             sf::Vector2f(newDirection.x, newDirection.y) * time);
  }
}

void MovementAnalyzer::SetPosition(const sf::Vector2f& coordinates) {
  entity.sprite.setPosition(coordinates.x, coordinates.y);
  camera.setCenter(coordinates.x, coordinates.y);
}

void MovementAnalyzer::SetOrigin(const sf::Vector2f& coordinates) {
  entity.sprite.setOrigin(coordinates);
}
