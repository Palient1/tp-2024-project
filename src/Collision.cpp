#include "Collision.h"

void Collision::HandleBlock() {
  sf::Vector2f currCenterCoord = {moveA.entity.GetSprite().getPosition().x,
                                  moveA.entity.GetSprite().getPosition().y};
  switch (moveA.dx) {
    case Null: fixEntityCoord.x = currCenterCoord.x;
      break;
    case Right: fixEntityCoord.x = currCenterCoord.x - preventMoveTermX;
      break;
    case Left: fixEntityCoord.x = currCenterCoord.x + preventMoveTermX;
      break;
  }
  switch (moveA.dy) {
    case Null: fixEntityCoord.y = currCenterCoord.y;
      break;
    case Up: fixEntityCoord.y = currCenterCoord.y + preventMoveTermY;
      break;
    case Down: fixEntityCoord.y = currCenterCoord.y - preventMoveTermY;
      break;
  }
}
