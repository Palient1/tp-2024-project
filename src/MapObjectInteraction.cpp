#include "MapObjectInteraction.h"

// PRIVATE METHODS

bool MapObjectInteraction::IsBlocked() {
  sf::FloatRect x = moveA.entity.GetSprite().getGlobalBounds();
  for (const auto& mapObject : allMapObjects.mapObjects) {
    if (mapObject.GetBorder().intersects(moveA.entity.GetSprite().getGlobalBounds())) {
      HandleBlock();
      return true;
    }
  }
  return false;
}

// PUBLIC METHODS

void MapObjectInteraction::Update() {
  if (IsBlocked()) {
    moveA.SetPosition(fixEntityCoord);
    moveA.camera.setCenter(fixEntityCoord.x, fixEntityCoord.y);
  }
}


