#include "AllMapObjects.h"

std::set<uint16_t> allowedTilesNumber = {23, 24, 25, 26};

// PRIVATE METHODS

sf::Vector3f AllMapObjects::GetRandomTileCoordinates() {
  sf::Vector3f result;
  uint16_t index = GetRandomMapIndex();

  // Checks if generated tile number is allowed and not occupied
  if ((occupiedTiles.find(index) != occupiedTiles.end()) ||
      (allowedTilesNumber.find(map.level[index]) == allowedTilesNumber.end())) {
    result = GetRandomTileCoordinates();
    return result;
  }

  result = sf::Vector3f(tileSize.x * (index % map.mapSize.x),
                        tileSize.y * (index / map.mapSize.x + 1),
                        index);
  occupiedTiles.insert(index);

  return result;
};

uint16_t AllMapObjects::GetRandomMapIndex() {
  std::random_device rd;
  std::uniform_int_distribution<uint16_t> dist(0, mapSamples[DefaultMap].size());
  return dist(rd);
}

void AllMapObjects::Revive(MapObject& object) {
  occupiedTiles.erase(object.tileIndex);
  sf::Vector3f newCoord = GetRandomTileCoordinates();
  object.sprite.setScale(1, 1);
  object.sprite.setPosition(newCoord.x, newCoord.y);
  object.SetBorderCoordinates(sf::Vector2f(newCoord.x, newCoord.y));
  object.tileIndex = newCoord.z;
  object.health = hashMapObjectHealth[object.objectType];
}

// CONSTRUCTOR

AllMapObjects::AllMapObjects(const TileMap& map) : mapObjects(), occupiedTiles(), map(map) {
  sf::Vector3f coord1 = GetRandomTileCoordinates();
  sf::Vector3f coord2 = GetRandomTileCoordinates();
  sf::Vector3f coord3 = GetRandomTileCoordinates();
  sf::Vector3f coord4 = GetRandomTileCoordinates();

  mapObjects.emplace_back("IronOre1.png", sf::IntRect(0, 0, 32, 32),
                          sf::Vector2f(coord1.x, coord1.y),
                          hashBordersRect[IronOre] + sf::Vector2f(coord1.x, coord1.y),
                          IronOre, coord1.z);
  mapObjects.emplace_back("Tree1.png", sf::IntRect(0, 0, 32, 64),
                          sf::Vector2f(coord2.x, coord2.y),
                          hashBordersRect[Tree] + sf::Vector2f(coord2.x, coord2.y),
                          Tree, coord2.z);
  mapObjects.emplace_back("IronOre1.png", sf::IntRect(0, 0, 32, 32),
                          sf::Vector2f(coord3.x, coord3.y),
                          hashBordersRect[IronOre] + sf::Vector2f(coord3.x, coord3.y),
                          IronOre, coord3.z);
  mapObjects.emplace_back("Tree2.png", sf::IntRect(0, 0, 32, 64),
                          sf::Vector2f(coord4.x, coord4.y),
                          hashBordersRect[Tree] + sf::Vector2f(coord4.x, coord4.y),
                          Tree, coord4.z);
}

// PUBLIC METHODS

void AllMapObjects::Draw(sf::RenderWindow& window) {
  for (const auto& object : mapObjects) {
    window.draw(object.GetSprite());
  }
}

void AllMapObjects::Update() {
  for (MapObject& object : mapObjects) {
    if (object.health == 0) {
      Revive(object);
    }
  }
}
