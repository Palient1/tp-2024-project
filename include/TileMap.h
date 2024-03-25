#pragma once
#ifndef MAGICTORIO_TILEMAP_H
#define MAGICTORIO_TILEMAP_H
#include <SFML/Graphics.hpp>
#include "Barrier.h"

class TileMap : public sf::Drawable, public sf::Transformable
{
    sf::VertexArray vertices;
    sf::Texture tilesTexture;

    // Pure virtual function from sf::Drawable
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

public:

    bool load(const sf::String& textureName, sf::Vector2u tileSize, const uint8_t* tiles,
              uint16_t width, uint16_t height, Barrier& barrier);
};

#endif //MAGICTORIO_TILEMAP_H
