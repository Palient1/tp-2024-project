#include "MapInteraction.h"

bool MapInteraction::isBlocked(MovementAnalyzer& moveA, const TileMap& map) {
  sf::Vector2f currCenterCoord = {moveA.entity.GetSprite().getPosition().x,
                                  moveA.entity.GetSprite().getPosition().y};
  currentTile = floor(currCenterCoord.y / tileSize.y) * map.GetMapSize().x +
                floor(currCenterCoord.x / tileSize.x);

  for (auto element : bannedTiles) {
    if (element == map.level[currentTile]) {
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
      return true;
    }
  }
  return false;
}

void MapInteraction::Update(MovementAnalyzer& moveA, const TileMap& map) {
  if (isBlocked(moveA, map)) {
    moveA.entity.sprite.setPosition(fixEntityCoord.x, fixEntityCoord.y);
    moveA.camera.setCenter(fixEntityCoord.x, fixEntityCoord.y);
  }
}