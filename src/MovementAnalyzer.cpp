#include "MovementAnalyzer.h"

// CONSTRUCTOR

MovementAnalyzer::MovementAnalyzer(Entity& entity, sf::View& camera, Storage& inventory) :
                                  entity(entity), camera(camera), inventory(inventory) {}

// PUBLIC METHODS

void MovementAnalyzer::MirrorX(Direction newDX) {
  if (newDX == dx) {
    return;
  }
  if (dx != Null) {
    entity.sprite.scale(-1.f, 1.f);
  }
  dx = newDX;
}

void MovementAnalyzer::Move(const sf::Vector2f& coordinates, float time) {
  Direction newDX = Null;
  if (coordinates.y > 0.f) { dy = Down; }
  if (coordinates.y < 0.f) { dy = Up; }
  if (coordinates.y == 0.f) { dy = Null; }
  if (coordinates.x > 0.f) { newDX = Right; }
  if (coordinates.x < 0.f) { newDX = Left; }
  if (coordinates.x == 0.f) { dx = Null; }
  if (newDX != Null) { this->MirrorX(newDX); }


  // Moves hero, camera and his inventory
  entity.sprite.move(coordinates.x * time, coordinates.y * time);
  camera.move(coordinates.x * time, coordinates.y * time);
  inventory.SetCoordinates(entity.sprite.getPosition() - sf::Vector2f(280, 18), coordinates * time);
}

void MovementAnalyzer::SetPosition(const sf::Vector2f& coordinates) {
  entity.sprite.setPosition(coordinates.x, coordinates.y);
  camera.setCenter(coordinates.x, coordinates.y);
}

void MovementAnalyzer::SetOrigin(const sf::Vector2f& coordinates) {
  entity.sprite.setOrigin(coordinates);
}
