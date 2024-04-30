#ifndef MAGICTORIO_MOVEMENTANALYER_H
#define MAGICTORIO_MOVEMENTANALYER_H
#include "Entity.h"

enum Direction {
    Null,
    Up,
    Down,
    Right,
    Left
};

class MovementAnalyzer {
  Entity& entity;
  Direction dx = Right;
  Direction dy = Null;

  friend class MapInteraction;

public:
    explicit MovementAnalyzer(Entity& entity);

    void MirrorX(Direction newDX);
    void Move(sf::Vector2f coordinates, float time);
    void ResetY() { dy = Null; }
    void ResetX() { dx = Null; }
};


#endif //MAGICTORIO_MOVEMENTANALYER_H
