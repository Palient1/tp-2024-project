#pragma once
#ifndef MAGICTORIO_TILEMAP_H
#define MAGICTORIO_TILEMAP_H
#include <SFML/Graphics.hpp>
#include "Barrier.h"
#include "MapSamples.h"

const sf::Vector2u tileSize = {32, 32};

// Tiles set

class TileMap : public sf::Drawable, public sf::Transformable {
    sf::VertexArray vertices;
    sf::Texture tilesTexture;
    sf::Vector2i mapSize;
    const std::vector<uint8_t> level = mapSamples[MapSamples::DefaultMap];

    // Pure virtual function from sf::Drawable
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    friend class MapInteraction;
    friend class AllMapObjects;

public:
    const sf::Vector2i& GetMapSize() const;

    bool load(const sf::String& textureName, uint16_t width, uint16_t height, Barrier& barrier);
};

#endif //MAGICTORIO_TILEMAP_H
