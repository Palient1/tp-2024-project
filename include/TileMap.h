#pragma once
#ifndef MAGICTORIO_TILEMAP_H
#define MAGICTORIO_TILEMAP_H
#include <SFML/Graphics.hpp>
#include "Barrier.h"

const sf::Vector2u tileSize = {32, 32};

// Tiles set
const uint8_t level[] =
        {
                27, 21, 21, 21, 21, 21, 21, 21, 21, 28, 27, 21, 21, 28, 18, 18,
                19, 23, 23, 23, 23, 23, 23, 24, 23, 20, 22, 25, 26, 20, 28, 18,
                19, 23, 24, 26, 24, 23, 25, 24, 26, 26, 26, 26, 26, 26, 17, 18,
                19, 23, 24, 24, 23, 26, 26, 26, 26, 14, 16, 23, 23, 24, 17, 18,
                19, 23, 23, 0, 26, 26, 26, 23, 24, 17, 19, 23, 23, 25, 17, 18,
                19, 24, 23, 25, 26, 24, 25, 25, 23, 17, 19, 23, 23, 23, 17, 18,
                19, 23, 23, 24, 26, 23, 25, 23, 25, 17, 19, 23, 23, 23, 17, 18,
                29, 15, 15, 15, 15, 15, 15, 15, 15, 30, 29, 15, 15, 15, 30, 18
        };

class TileMap : public sf::Drawable, public sf::Transformable {
    sf::VertexArray vertices;
    sf::Texture tilesTexture;
    sf::Vector2i mapSize;

    // Pure virtual function from sf::Drawable
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    friend class MapIntegration;

public:
    const sf::Vector2i& GetMapSize() const;

    bool load(const sf::String& textureName, const uint8_t* tiles,
              uint16_t width, uint16_t height, Barrier& barrier);
};

#endif //MAGICTORIO_TILEMAP_H
