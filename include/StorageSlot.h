#ifndef MAGICTORIO_STORAGESLOT_H
#define MAGICTORIO_STORAGESLOT_H
#include "Item.h"

extern std::unordered_map<ItemName, uint8_t> hashItemsMaxAmount;

struct StorageSlot {
protected:
  Item item;

  // Item's amount in slot and sf::Text for render
  //sf::Font font;
  //sf::Text textAmount;
  uint8_t amount = 0;
  uint8_t maxAmount;

  friend class Storage;

public:
  StorageSlot(const ItemName& itemName, const uint8_t& amount, const sf::Vector2f& coordinates);
  explicit StorageSlot(const sf::Vector2f& coordinates) : StorageSlot(ItemName::Null, 0, coordinates) {}
  StorageSlot(const StorageSlot& slot, const uint8_t& amount);
  StorageSlot(const StorageSlot* slot, const uint8_t& amount);

  StorageSlot& operator= (const StorageSlot& slot);

  void Draw(sf::RenderWindow& window) const;
};

#endif //MAGICTORIO_STORAGESLOT_H
