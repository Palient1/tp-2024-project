#include "MovementAnalyzer.h"

// CONSTRUCTOR

MovementAnalyzer::MovementAnalyzer(Entity& entity) : entity(entity) {}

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

void MovementAnalyzer::Move(sf::Vector2f coordinates, float time) {
  Direction newDX = Null;
  if (coordinates.y > 0.f) { dy = Down; }
  if (coordinates.y < 0.f) { dy = Up; }
  if (coordinates.y == 0.f) { dy = Null; }
  if (coordinates.x > 0.f) { newDX = Right; }
  if (coordinates.x < 0.f) { newDX = Left; }
  if (coordinates.x == 0.f) { dx = Null; }
  if (newDX != Null) { this->MirrorX(newDX); }
  entity.sprite.move(coordinates.x * time, coordinates.y * time);
}
