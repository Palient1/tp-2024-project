#include "RenderObject.h"

RenderObject::RenderObject(const sf::String& textureName, const sf::IntRect& objectSize,
                           const sf::Vector2f& coordinates) : objectSize(objectSize) {

  texture.loadFromFile("textures/Textures/" + textureName);
  sprite.setTexture(texture);
  sprite.setTextureRect(objectSize);
  sprite.setOrigin(0, objectSize.height);
  sprite.setPosition(coordinates);
}

RenderObject::RenderObject(const RenderObject& renderObject) : texture(renderObject.texture), objectSize(renderObject.objectSize) {
  sprite.setTexture(texture);
  sprite.setTextureRect(objectSize);
  sprite.setPosition(renderObject.GetSprite().getGlobalBounds().left,
                     renderObject.GetSprite().getGlobalBounds().top);
}
