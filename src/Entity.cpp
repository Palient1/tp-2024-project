#include "../include/Entity.h"


// CONSTRUCTOR


// PUBLIC METHODS

bool Entity::SetTexture(const sf::String& textureName) {
  if (!texture.loadFromFile("textures/Textures/" + textureName)) {
    return false;
  }
  sprite.setTexture(texture);
  return true;
}

sf::Sprite Entity::GetSprite() const {
  return sprite;
}
