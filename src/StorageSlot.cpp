#include "../include/StorageSlot.h"

StorageSlot::StorageSlot(const ItemName& itemName, const uint8_t& amount, const sf::Vector2f& coordinates) :
                              item(itemName, coordinates), amount(amount),
                              maxAmount(hashItemsMaxAmount[itemName]) {
  //font.loadFromFile("../textures/Fonts/AdobeGothicStd-Bold.otf");
  //textAmount.setFont(font);
  //textAmount.setString(sf::String(std::to_string(amount)));
  //textAmount.scale(0.3f, 0.3f);
  //textAmount.setPosition(coordinates.x + 23, coordinates.y - 11);
}

StorageSlot::StorageSlot(const StorageSlot& slot, const uint8_t& amount) :
                                item(slot.item), amount(amount),
                                maxAmount(slot.maxAmount)
                                //, font(slot.font),
                                //textAmount(slot.textAmount)
                                {
  //font.loadFromFile("../textures/Fonts/AdobeGothicStd-Bold.otf");
  //textAmount.setFont(font);
  //textAmount.setString(sf::String(std::to_string(amount)));
  //textAmount.setPosition(slot.textAmount.getGlobalBounds().left,
  //                       slot.textAmount.getGlobalBounds().top);
}

StorageSlot::StorageSlot(const StorageSlot* slot, const uint8_t& amount) :
                                item(slot->item), amount(amount),
                                maxAmount(slot->maxAmount)
                                //          ,
                                //font(slot->font),
                                //textAmount(slot->textAmount)
                                {
  //font.loadFromFile("../textures/Fonts/AdobeGothicStd-Bold.otf");
  //textAmount.setFont(font);
  //textAmount.setString(sf::String(std::to_string(amount)));
  //textAmount.setPosition(slot->textAmount.getGlobalBounds().left,
  //                       slot->textAmount.getGlobalBounds().top);
}

StorageSlot& StorageSlot::operator=(const StorageSlot& slot) = default;



void StorageSlot::Draw(sf::RenderWindow& window) const {
  item.Draw(window);
  //if (item.GetName() != ItemName::Null) {
  //  window.draw(textAmount);
  //}
}