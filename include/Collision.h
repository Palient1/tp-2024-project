#ifndef MAGICTORIO__COLLISION_H_
#define MAGICTORIO__COLLISION_H_
#include "MovementAnalyzer.h"

class Collision {
 protected:
  MovementAnalyzer& moveA;
  sf::Vector2f fixEntityCoord;
  constexpr static const float preventMoveTermY = 2;
  constexpr static const float preventMoveTermX = 2;

  void HandleBlock();

 public:

  explicit Collision(MovementAnalyzer& moveA) : moveA(moveA) {}
};

#endif //MAGICTORIO__COLLISION_H_
