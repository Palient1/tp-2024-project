#include "Collision.h"

void Collision::HandleBlock() {
  sf::Vector2f currCenterCoord = {moveA.entity.GetSprite().getPosition().x,
                                  moveA.entity.GetSprite().getPosition().y};
  switch (moveA.direction.x) {
    case 0:
      fixEntityCoord.x = currCenterCoord.x;
      moveA.MirrorX(0);
      break;
    case 1:
      fixEntityCoord.x = currCenterCoord.x - preventMoveTermX;
      moveA.MirrorX(1);
      break;
    case -1:
      fixEntityCoord.x = currCenterCoord.x + preventMoveTermX;
      moveA.MirrorX(-1);
      break;
  }
  switch (moveA.direction.y) {
    case 0:
      fixEntityCoord.y = currCenterCoord.y;
      moveA.direction.y = 0;
      break;
    case -1:
      fixEntityCoord.y = currCenterCoord.y + preventMoveTermY;
      moveA.direction.y = -1;
      break;
    case 1:
      fixEntityCoord.y = currCenterCoord.y - preventMoveTermY;
      moveA.direction.y = 1;
      break;
  }
}
