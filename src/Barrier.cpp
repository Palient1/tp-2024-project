#include "../include/Barrier.h"

std::vector<uint8_t> bannedTiles = {14, 15, 16, 17, 18, 19, 20, 21, 22, 27, 28, 29, 30};

// PRIVATE METHODS

void Barrier::draw(sf::RenderTarget& target, sf::RenderStates states) const {
  states.transform *= getTransform();
  states.texture = &texture;
  target.draw(vertices, states);
}


// CONSTRUCTOR

Barrier::Barrier() {
  vertices.resize(0);
  vertices.setPrimitiveType(sf::PrimitiveType::Triangles);
}

// PUBLIC METHODS

bool Barrier::SetTexture() {
  if (!texture.loadFromFile("textures/Textures/Barrier.png")) {
    return false;
  }
  return true;
}

void Barrier::LoadVertices(sf::Vector2u tileSize, uint16_t tileCoordinateX, uint16_t tileCoordinateY) {

  size_t oldVerticesAmount = vertices.getVertexCount();
  vertices.resize(oldVerticesAmount + 6);
  sf::Vertex* triangles = &vertices[oldVerticesAmount];


  // Set 6 vertices of two triangles
  triangles[0].position = sf::Vector2f(tileCoordinateX * tileSize.x, tileCoordinateY * tileSize.y);
  triangles[1].position = sf::Vector2f((tileCoordinateX + 1) * tileSize.x, tileCoordinateY * tileSize.y);
  triangles[2].position = sf::Vector2f(tileCoordinateX * tileSize.x, (tileCoordinateY + 1) * tileSize.y);
  triangles[3].position = sf::Vector2f(tileCoordinateX * tileSize.x, (tileCoordinateY + 1) * tileSize.y);
  triangles[4].position = sf::Vector2f((tileCoordinateX + 1) * tileSize.x, tileCoordinateY * tileSize.y);
  triangles[5].position = sf::Vector2f((tileCoordinateX + 1) * tileSize.x, (tileCoordinateY + 1) * tileSize.y);

  // Set each vertex texture's coordinates
  triangles[0].texCoords = sf::Vector2f(0, 0);
  triangles[1].texCoords = sf::Vector2f(tileSize.x, 0);
  triangles[2].texCoords = sf::Vector2f(0, tileSize.y);
  triangles[3].texCoords = sf::Vector2f(0, tileSize.y);
  triangles[4].texCoords = sf::Vector2f(tileSize.x, 0);
  triangles[5].texCoords = sf::Vector2f(tileSize.x, tileSize.y);
}
