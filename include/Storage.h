#pragma once
#ifndef MAGICTORIO_INVENTORY_H
#define MAGICTORIO_INVENTORY_H
#include "StorageSlot.h"
#include "RenderObject.h"
#include <list>

const sf::Vector2f storageHUDGap= {4, 4};
const sf::Vector2f slotGap = {33, 33};

class Storage : public RenderObject {
  sf::Vector2u storageSize;
  std::list<StorageSlot> slots;
  bool isShown = false;
  std::list<StorageSlot>::iterator currEmptySlot;

  StorageSlot* FindSlot(const ItemName& name);
  sf::Vector2f GetSlotPosition(uint8_t slotNum);

public:

  Storage(const sf::String& textureName,  const sf::Vector2u& storageSize,
          const sf::IntRect& objectSize, const sf::Vector2f& coordinates);

  void ChangeVisibility() { isShown = !isShown; }
  bool IsShown() const { return isShown; }

  void AddItem(ItemName itemName, uint16_t amount);

  void Draw(sf::RenderWindow& window) const;

  void SetCoordinates(const sf::Vector2f& coordinates, const sf::Vector2f& moveSlots);
};


#endif //MAGICTORIO_INVENTORY_H
