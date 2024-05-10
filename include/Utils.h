#ifndef MAGICTORIO_UTILS_H
#define MAGICTORIO_UTILS_H
#include <SFML/Graphics.hpp>
#include "Entity.h"
#include "Animator.h"
#include "MapInteraction.h"
#include "MovementAnalyzer.h"
#include "Storage.h"
#include "AllMapObjects.h"
#include <list>

extern std::list<Animation> allAnimations;
extern sf::Vector2f heroSize;

void SetInitialPosition(MovementAnalyzer& entity, const sf::Vector2f& topLeftCoord);


void HandleEventsBeforeGame(sf::Event& event, sf::RenderWindow& window, bool& playPressed, RenderObject& button);
void HandleEvents(sf::Event& event, MovementAnalyzer& moveA, bool& isRunning,
                  sf::RenderWindow& window, Storage& storage, AllMapObjects& allMapObjects,
                  sf::View& view);

void HandleMovement(MovementAnalyzer& moveA, bool& isRunning, const float& time, MapInteraction& mapI, const TileMap& map);

void SetAnimations();

#endif //MAGICTORIO_UTILS_H
