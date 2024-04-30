#ifndef MAGICTORIO_RENDEROBJECT_H
#define MAGICTORIO_RENDEROBJECT_H
#include "SFML/Graphics.hpp"

class RenderObject {
protected:
    sf::Texture texture;
    sf::Sprite sprite;
    sf::IntRect objectSize;

public:
    RenderObject(const sf::String& textureName, const sf::IntRect& objectSize, const sf::Vector2f& coordinates);
    virtual ~RenderObject() = default;
    RenderObject(const RenderObject& renderObject);


    const sf::Sprite& GetSprite() const { return sprite; }
};


#endif //MAGICTORIO_RENDEROBJECT_H
