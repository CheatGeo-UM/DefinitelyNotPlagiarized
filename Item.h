#ifndef DEFINITELYNOTPLAGIARIZED_ITEM_H
#define DEFINITELYNOTPLAGIARIZED_ITEM_H

#include <string>

class Item {
private:
        std::string itemName;
        std::string itemType;

        int itemValue;
        int itemQuantity;

public:
        Item(std::string name, std::string type, int value, int quantity)
            : itemName(name),
              itemType(type),
              itemValue(value),
              itemQuantity(quantity) {}

        std::string getItemName() const {
                return itemName;
        }

        std::string getItemType() const {
                return itemType;
        }

        int getItemValue() const {
                return itemValue;
        }

        int getItemQuantity() const {
                return itemQuantity;
        }

        bool checkQuantity() const {
                return itemQuantity > 0;
        }

        void useItem() {
                if (itemQuantity > 0) {
                        itemQuantity--;
                }
        }
};

#endif