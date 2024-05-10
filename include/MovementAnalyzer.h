#ifndef MAGICTORIO_MOVEMENTANALYER_H
#define MAGICTORIO_MOVEMENTANALYER_H
#include "Entity.h"
#include "Storage.h"

class MovementAnalyzer {
  Entity& entity;
  sf::View& camera;
  Storage& inventory;
  sf::Vector2i direction;

  friend class MapInteraction;
  friend class Collision;
  friend class MapObjectInteraction;

public:
    MovementAnalyzer(Entity& entity, sf::View& camera, Storage& inventory);

    void MirrorX(const int& newDX);
    void Move(const sf::Vector2i& coordinates, float time);
    void SetPosition(const sf::Vector2f& coordinates);
    void SetOrigin(const sf::Vector2f& coordinates);
    void ResetY() { direction.y = 0; }
    void ResetX() { direction.x = 0; }
};

#endif //MAGICTORIO_MOVEMENTANALYER_H
