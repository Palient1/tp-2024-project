#ifndef MAGICTORIO_MOVEMENTANALYER_H
#define MAGICTORIO_MOVEMENTANALYER_H
#include "Entity.h"
#include "Storage.h"

enum Direction {
    Null,
    Up,
    Down,
    Right,
    Left
};

class MovementAnalyzer {
  Entity& entity;
  sf::View& camera;
  Storage& inventory;

  Direction dx = Right;
  Direction dy = Null;

  friend class MapInteraction;
  friend class Collision;
  friend class MapObjectInteraction;

public:
    MovementAnalyzer(Entity& entity, sf::View& camera, Storage& inventory);

    void MirrorX(Direction newDX);
    void Move(const sf::Vector2f& coordinates, float time);
    void SetPosition(const sf::Vector2f& coordinates);
    void SetOrigin(const sf::Vector2f& coordinates);
    void ResetY() { dy = Null; }
    void ResetX() { dx = Null; }
};

#endif //MAGICTORIO_MOVEMENTANALYER_H
