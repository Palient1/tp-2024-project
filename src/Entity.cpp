#include "../include/Entity.h"


// CONSTRUCTOR


// PUBLIC METHODS

bool Entity::SetImage(sf::String imageName) {

  if (!image.loadFromFile("textures/" + imageName)) {
    return false;
  }
  texture.loadFromImage(image);
  sprite.setTexture(texture);
  return true;
}

sf::Texture& Entity::GetTexture() {
  return texture;
}

sf::Sprite& Entity::GetSprite() {
  return sprite;
}
bool& Entity::GetDirection() {
  return direction;
}



// CONSTRUCTOR
