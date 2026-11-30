#ifndef DEFINITELYNOTPLAGIARIZED_ITEM_H
#define DEFINITELYNOTPLAGIARIZED_ITEM_H
#include <string>

class Item {
private:
        // Private string and int variables for use with item implementation. I think this counts as Encapsulation.
        string itemName, itemType;
        int itemValue, itemQuantity;
public: // These allow outside portions of the program to use the member variables here.
        // Aside from useItem, none of these can change any of the values directly, though.
        Item(string name, string type, int value, int quantity)
                : itemName(name), itemType(type), itemValue(value), itemQuantity(quantity) {

        }

        string getItemName() const {
                return itemName;
        }

        string getItemType() const {
                return itemType;
        }

        int getItemValue() const {
                return itemValue;
        }

        int getItemQuantity() const {
                return itemQuantity;
        }

        bool checkQuantity() const {
                if (itemQuantity < 1) {
                        return false;
                }
                return true;
        }

        void useItem() {
                itemQuantity--;
        }
};



#endif //DEFINITELYNOTPLAGIARIZED_ITEM_H
