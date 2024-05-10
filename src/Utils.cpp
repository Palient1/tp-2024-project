#include "../include/Utils.h"
#include <iostream>

sf::Vector2f heroSize = sf::Vector2f(16, 16);
std::list<Animation> allAnimations;

void SetInitialPosition(MovementAnalyzer& moveA, const sf::Vector2f& topLeftCoord) {
  //entity.GetSprite().setPosition(110 + topLeftCoord.x, 140 + topLeftCoord.y);
  moveA.SetPosition(topLeftCoord + sf::Vector2f(110, 110));
  moveA.SetOrigin(sf::Vector2f(heroSize.x / 2, heroSize.y / 2));
}

void HandleEventsBeforeGame(sf::Event& event, sf::RenderWindow& window, bool& playPressed, RenderObject& button) {
  if (event.type == sf::Event::Closed) {
    window.close();
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::Escape) {
    window.close();
  }
  if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left &&
      button.GetSprite().getGlobalBounds().contains(sf::Mouse::getPosition(window).x,
                                                    sf::Mouse::getPosition(window).y)) {
    playPressed = true;
  }
}

bool BorderContainsCursor(const MapObject& obj, const sf::RenderWindow& window, const sf::View& view) {
  sf::Vector2i coord = sf::Mouse::getPosition();
  sf::Vector2f viewport = window.mapPixelToCoords(coord, view) - sf::Vector2f(0, 10);
  return obj.GetSprite().getGlobalBounds().contains(viewport.x, viewport.y);
}

void HandleEvents(sf::Event& event, MovementAnalyzer& moveA, bool& isRunning,
                  sf::RenderWindow& window, Storage& storage, AllMapObjects& allMapObjects,
                  sf::View& view) {
  if (event.type == sf::Event::Closed) {
    window.close();
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::Escape) {
    window.close();
  }

  // MAP OBJECTS

  if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
     for (auto& obj : allMapObjects.mapObjects) {
       if (BorderContainsCursor(obj, window, view)) {
         obj.Damage(1);
         storage.AddItem(hashObjectTypeName[obj.GetObjectType()], 1);
         allMapObjects.Update();
       }
     }
    }

  // INVENTORY
  if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::E) {
    storage.ChangeVisibility();
  }
  if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::I) {
    storage.AddItem(ItemName::IronOre, 1);
  }
  if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::L) {
    storage.AddItem(ItemName::Wood, 1);
  }

  // HERO MOVEMENT
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::A) {
    isRunning = false;
    moveA.ResetX();
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::D) {
    isRunning = false;
    moveA.ResetX();
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::W) {
    isRunning = false;
    moveA.ResetY();
  }
  if (event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::S) {
    isRunning = false;
    moveA.ResetY();
  }
}

void HandleMovement(MovementAnalyzer& moveA, bool& isRunning, const float& time,
                    MapInteraction& mapI, const TileMap& map) {

  if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
    isRunning = true;
    moveA.Move({-1, 0}, time);
    mapI.Update(map);
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
    isRunning = true;
    moveA.Move({1, 0}, time);
    mapI.Update(map);
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
    isRunning = true;
    moveA.Move({0, -1}, time);
    mapI.Update(map);
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
    isRunning = true;
    moveA.Move({0, 1}, time);
    mapI.Update(map);
  }
}

void SetAnimations() {
  allAnimations.emplace_back(AnimationName::Idle, "HeroMovement.png", sf::milliseconds(750), true);
  allAnimations.emplace_back(AnimationName::Run, "HeroMovement.png", sf::milliseconds(500), true);
  auto it = allAnimations.begin();
  it->AddFrames(sf::Vector2f(0, 0), heroSize, 6, 1);
  std::advance(it, 1);
  it->AddFrames(sf::Vector2f(0, 16), heroSize, 6, 1);
}