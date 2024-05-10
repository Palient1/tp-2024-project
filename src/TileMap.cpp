#include "../include/TileMap.h"



// PRIVATE METHODS

void TileMap::draw(sf::RenderTarget& target, sf::RenderStates states) const {
  states.transform *= getTransform();
  states.texture = &tilesTexture;
  target.draw(vertices, states);
}


// PUBLIC METHODS

const sf::Vector2i& TileMap::GetMapSize() const { return mapSize; }

bool TileMap::load(const sf::String& textureName, uint16_t width, uint16_t height, Barrier& barrier) {
  mapSize = {width, height};

  // Load the texture
  if (!tilesTexture.loadFromFile("textures/Textures/" + textureName))
    return false;

  // Resize the vertex array to fit the level size
  vertices.setPrimitiveType(sf::Triangles);
  vertices.resize(width * height * 6);

  // Set two triangles for every tile
  for (unsigned int i = 0; i < width; ++i)
    for (unsigned int j = 0; j < height; ++j)
    {
      // Current tile number
      int tileNumber = level[i + j * width];

      // If tile number is banned, creates barrier on it
      for (uint8_t element : bannedTiles) {
        if (tileNumber == element) {
          barrier.LoadVertices(tileSize, i, j);
        }
      }

      // Tile's coordinates in the texture
      int tu = tileNumber % (tilesTexture.getSize().x / tileSize.x);
      int tv = tileNumber / (tilesTexture.getSize().x / tileSize.x);

      // Array of vertices of current tile
      sf::Vertex* triangles = &vertices[(i + j * width) * 6];

      // Set 6 vertices of two triangles
      triangles[0].position = sf::Vector2f(i * tileSize.x, j * tileSize.y);
      triangles[1].position = sf::Vector2f((i + 1) * tileSize.x, j * tileSize.y);
      triangles[2].position = sf::Vector2f(i * tileSize.x, (j + 1) * tileSize.y);
      triangles[3].position = sf::Vector2f(i * tileSize.x, (j + 1) * tileSize.y);
      triangles[4].position = sf::Vector2f((i + 1) * tileSize.x, j * tileSize.y);
      triangles[5].position = sf::Vector2f((i + 1) * tileSize.x, (j + 1) * tileSize.y);

      // Set each vertex texture's coordinates
      triangles[0].texCoords = sf::Vector2f(tu * tileSize.x, tv * tileSize.y);
      triangles[1].texCoords = sf::Vector2f((tu + 1) * tileSize.x, tv * tileSize.y);
      triangles[2].texCoords = sf::Vector2f(tu * tileSize.x, (tv + 1) * tileSize.y);
      triangles[3].texCoords = sf::Vector2f(tu * tileSize.x, (tv + 1) * tileSize.y);
      triangles[4].texCoords = sf::Vector2f((tu + 1) * tileSize.x, tv * tileSize.y);
      triangles[5].texCoords = sf::Vector2f((tu + 1) * tileSize.x, (tv + 1) * tileSize.y);
    }

  //for (int i = 0; i < 434; ++i) {
  //  level.push_back(mapSamples["defaultMap"][i].asInt());
  //}

  return true;
}
