#include "MapInteraction.h"

// PRIVATE METHODS

// Checks if entity is blocked tile and fixes its coordinates if true
bool MapInteraction::isBlocked(const TileMap& map) {
  sf::Vector2f currCenterCoord = {moveA.entity.GetSprite().getPosition().x,
                                  moveA.entity.GetSprite().getPosition().y};
  currentTile = floor(currCenterCoord.y / tileSize.y) * map.GetMapSize().x +
                floor(currCenterCoord.x / tileSize.x);

  for (auto element : bannedTiles) {
    if (element == map.level[currentTile]) {
      HandleBlock();
      return true;
    }
  }
  return false;
}

// PUBLIC METHODS

void MapInteraction::Update(const TileMap& map) {
  if (isBlocked(map)) {
    moveA.entity.sprite.setPosition(fixEntityCoord.x, fixEntityCoord.y);
    moveA.camera.setCenter(fixEntityCoord.x, fixEntityCoord.y);
  }
}
