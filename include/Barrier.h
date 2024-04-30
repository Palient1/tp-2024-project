#pragma once
#ifndef MAGICTORIO_BARRIER_H
#define MAGICTORIO_BARRIER_H
#include<vector>
#include <SFML/Graphics.hpp>

extern std::vector<uint8_t> bannedTiles;

class Barrier : public sf::Drawable, public sf::Transformable {
    sf::VertexArray vertices;
    sf::Texture texture;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    friend class MapIntegration;

public:
    Barrier();

    bool SetTexture();
    void LoadVertices(sf::Vector2u tileSize, uint16_t tileCoordinateX, uint16_t tileCoordinateY);
};

#endif //MAGICTORIO_BARRIER_H