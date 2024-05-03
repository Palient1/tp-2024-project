#include "AllMapObjects.h"

 std::set<uint16_t> allowedTilesNumber = {24, 25};


// PRIVATE METHODS

sf::Vector2f AllMapObjects::GetRandomTileCoordinates() {
  sf::Vector2f result;
  uint16_t index = GetRandomMapIndex();

  int x = map.level[index];

  // Checks if generated tile number is allowed and not occupied
  if ((occupiedTiles.find(index) != occupiedTiles.end()) ||
      (allowedTilesNumber.find(map.level[index]) == allowedTilesNumber.end())) {
    result = GetRandomTileCoordinates();
    return result;
  }

  result = sf::Vector2f(tileSize.x * (index % map.mapSize.x),
                        tileSize.y * (index / map.mapSize.x + 1));
  occupiedTiles.insert(index);

  return result;
};

uint16_t AllMapObjects::GetRandomMapIndex() {
  std::random_device rd;
  std::uniform_int_distribution<uint16_t> dist(0, mapSamples[DefaultMap].size());
  return dist(rd);
}

// CONSTRUCTOR

AllMapObjects::AllMapObjects(const TileMap& map) : mapObjects(), occupiedTiles(), map(map) {
  sf::Vector2f coord1 = GetRandomTileCoordinates();
  sf::Vector2f coord2 = GetRandomTileCoordinates();

  mapObjects.emplace_back("IronOre1.png", sf::IntRect(0, 0, 32, 32),
                          coord1,
                          sf::FloatRect(coord1.x + 7.5f, coord1.y - 15, 15.f, 15.f), IronOre);
  mapObjects.emplace_back("Tree1.png", sf::IntRect(0, 0, 32, 64),
                          coord2,
                          sf::FloatRect(coord2.x + 6, coord2.y - 200, 10.f, 10.f), Tree);
}

// PUBLIC METHODS

void AllMapObjects::Draw(sf::RenderWindow& window) {
  for (const auto& object : mapObjects) {
    window.draw(object.GetSprite());
  }
}
