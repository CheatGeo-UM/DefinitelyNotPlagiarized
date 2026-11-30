#ifndef DEFINITELYNOTPLAGIARIZED_BATTLE_H
#define DEFINITELYNOTPLAGIARIZED_BATTLE_H
#ifndef BATTLE_H
#define BATTLE_H

#include <iostream>
#include <list>
#include <stack>
#include <string>
#include <vector>

#include "Creature.h"
#include "BattleState.h"
#include "Item.h"

// ENCAPSULATION: Battle's internal data is private.
class Battle {
private:
    // POLYMORPHISM: Base-class pointers can reference derived SubCreature objects.
    Creature* player;
    Creature* enemy;
    // Two vectors that are used with takeTurns defined in startBattle.
    vector<Item> pItem;
    vector<Item> eItem;
    // Similar to the vectors above, these allow for separate tracking on who is defending.
    bool pDefending = false, eDefending = false;
    // The special counts allow for separate cooldown counts on Special Moves.
    int pSpecialCount = 0, eSpecialCount = 0;
    // All three of these non-pointer sets above work specifically for tracking separately for player and enemy creature.

    // STL LIST: Stores previous battle states.
    list<BattleState> history;

    bool effective(string a, string d) {
        return (a == "Fire" && d == "Grass") ||
               (a == "Grass" && d == "Water") ||
               (a == "Water" && d == "Fire");
    }

    void saveState() {
        BattleState s;
        s.playerHP = player->getHealth();
        s.enemyHP = enemy->getHealth();
        s.playerDefense = player->getDefense();
        s.enemyDefense = enemy->getDefense();
        history.push_back(s);
    }

    void takeTurn(Creature* a, Creature* d, bool& defensive, bool& defending, int& specialCount, vector<Item>& items) {
        const auto& moves = a->getMoves();
        int choice = 0;
        specialCount++; // This increments each special move with a cooldown, places outside the loop so it doesn't trigger multiple times if items are unavailable.
        defensive = false; // This resets the current turn creature's defending state, regardless of if it was attacked on the prior turn or not.

        while (true) { // This allows the item menu to return here when an item is no longer available but chosen,
            // or if no items are available but someone chooses to try using them anyway.
            // It applies specifically to item usage, in case items are used up partially or completely.
            cout << "\n" << a->getName() << "'s turn!\n"
                 << "1. " << moves[0].getName() << " (Attack)\n"
                 << "2. " << moves[1].getName() << " (Defend)\n"
                 << "3. " << moves[2].getName() << " (Heal)\n"
                 << "4. " << moves[3].getName() << " (Special)\n"
                 << "5. " << "Use An Item (Item)\n"
                 << "Choose: ";

            while (!(cin >> choice) || (choice < 1 || choice > 5)
                || (choice == 4 && specialCount < 5)) {
                cin.clear();
                cin.ignore(10000, '\n');
                if (choice == 4 && specialCount < 5) {
                    cout << "You have " << 5 - specialCount << " turns left before the special ability can be used.\n"
                         << "Enter 1, 2, 3, 4, or 5: ";
                }
                else
                    cout << "Enter 1, 2, 3, 4, or 5: ";
                }

            if (choice != 5) {
                break; // This ends the while (true) loop if the item choice is not used.
            }
            bool hasItems = false; // This sets the "if" check below to automatically reset back to the combat menu if no items are available.
            for (int i = 0; i < 3; i++) { // This "for" loop checks if there are items left for the current turn's creature.
                //If there are, it sets hasItems to true and allows the item menu to be output.
                if (items[i].checkQuantity()) {
                    hasItems = true;
                }
            }
            if (!hasItems) { // A simple check to allow the while (true) loop to reset to the combat menu when the item choice is entered.
                cout << "You are out of items to use.\n"
                     << "Returning to combat menu.\n";
                continue;
            }

            if (choice == 5) { // The item menu selection, which is shown here first to more easily allow the while (true) loop
                //to function as a reset point to the combat menu so long as items are chosen, but one or more are unavailable.
                int itemChoice;
                cout << a->getName() << " is considering an item.\n"
                     << "1." << items[0].getItemName() << " ("
                     << items[0].getItemQuantity() << " remaining)\n"
                     << "2." << items[1].getItemName() << " ("
                     << items[1].getItemQuantity() << " remaining)\n"
                     << "3." << items[2].getItemName() << " ("
                     << items[2].getItemQuantity() << " remaining)\n"
                     << "What item will you give to " << a->getName() << "?\n"
                     << "Choice: ";
                while (!(cin >> itemChoice) || (itemChoice != 1 && itemChoice != 2 && itemChoice != 3)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "What item do you want to give to " << a->getName() << "?\n"
                         << "Choice: ";
                }
                if (!items[itemChoice-1].checkQuantity()) {
                    cout << "You don't have any "
                         << items[itemChoice-1].getItemName()
                         << "s left to give to " << a->getName() << ".\n"
                         << "Returning to combat menu.\n";
                    continue;
                }
                if (items[itemChoice-1].checkQuantity()) {
                    cout << a->getName() << " received a "
                         << items[itemChoice-1].getItemName() << "\n";
                    items[itemChoice-1].useItem();
                    cout << "You have " << items[itemChoice-1].getItemQuantity()
                         << " " << items[itemChoice-1].getItemName() << " left.\n";
                    if (itemChoice == 1) {
                        int oldHealth = a->getHealth();
                        a->heal(items[itemChoice-1].getItemValue());
                        int actualRecovery = a->getHealth() - oldHealth;
                        cout << a->getName() << " recovered "
                             << actualRecovery << " HP.\n";
                    }
                    else if (itemChoice == 2) {
                        cout << a->getName() << " launched a " << items[itemChoice-1].getItemName()
                             << " dealing " << items[itemChoice-1].getItemValue() << " damage!\n";
                        d->takeDamage(items[itemChoice-1].getItemValue());
                    }
                    else if (itemChoice == 3) {
                        cout << a->getName() << " gained "
                             << items[itemChoice-1].getItemValue() << " more defense.\n";
                        a->boostDefense(items[itemChoice-1].getItemValue());
                    }
                    return; // When an item is used, this finishes the turn after the effects are applied.
                            // If you want items to be used freely, you can remove this and the program should still function.
                            // At the very least, that's how it worked near the end anyway, before I found why it was allowing multiple item usages per turn.
                }
            }
        }
            //MoveSet m = moves[choice - 1]; // I commented this out because I suspected it was causing crashes with item interactions. It could probably be added back in here, but
            // I have already added this to each individual part that used choices 1-4. It works the same inside the non-item choices, so I haven't tried to change it back.

            //cout << a->getName() << " uses " << m.getName() << "!\n";
            if (choice == 1) {
                MoveSet m = moves[choice - 1];
                cout << a->getName() << " uses " << m.getName() << "!\n";
                int creatureAttack = a->getAttack();
                int movePower = m.getAttack();
                int damage = movePower + creatureAttack;

                if (defending && choice == 1) {
                    damage /= 2;
                    cout << d->getName() << " blocks half of the damage!\n";
                }
                damage = damage - d->getDefense();
                if (damage <= 0) damage = 1;
                if (effective(a->getSpecies(), d->getSpecies())) {
                    damage *= 2;
                    cout << "Super effective!\n";
                }
                d->takeDamage(damage);
            }
            else if (choice == 2) {
                MoveSet m = moves[choice - 1];
                cout << a->getName() << " uses " << m.getName() << "!\n";
                a->boostDefense(m.getDefense());
                defensive = true;
                cout << a->getName() << " raised its defenses!\n";
            }
            else if (choice == 3) {
                MoveSet m = moves[choice - 1];
                cout << a->getName() << " uses " << m.getName() << "!\n";
                int recover = m.getHeal();
                cout << a->getName() << " recovered " << recover << " health!\n";
                a->heal(recover);
            }
            else if (choice == 4) {
                MoveSet m = moves[choice - 1];
                cout << a->getName() << " uses " << m.getName() << "!\n";
                int recover;
                int damage;
                if (a->getSpecies() == "Fire" ) {
                    int defenseReduction = d->getDefense() / 2;
                    d->boostDefense(-defenseReduction);
                    damage = a->getAttack() + m.getAttack() - d->getDefense();
                    recover = m.getHeal();
                    if (damage <= 0) damage = 1;
                    if (effective(a->getSpecies(), d->getSpecies())) {
                        damage *= 2;
                        cout << "Super effective!\n";
                    }
                    cout << a->getName() << " recovered " << recover << " health!\n"
                         << d->getName() << " lost some defense!\n";
                    specialCount = 0;
                    a->heal(recover);
                    d->takeDamage(damage);
                }
                if (a->getSpecies() == "Grass" ) {
                    defending = false;
                    damage = a->getAttack() + m.getAttack();
                    if (damage <= 0) damage = 1;
                    cout //<< a->getName() << " used its special ability Roots From Below!\n"
                         << a->getName() << " ignores " << d->getName()  << "'s defense!\n";
                    specialCount = 0;
                    d->takeDamage(damage);
                }
                if (a->getSpecies() == "Water" ) {
                    damage = a->getAttack() + m.getAttack() - d->getDefense();
                    defensive = true;
                    if (damage <= 0) damage = 1;
                    if (effective(a->getSpecies(), d->getSpecies())) {
                        damage *= 2;
                        cout << "Super effective!\n";
                    }
                    cout //<< a->getName() << " used its special ability Permafrost and prepared its guard!\n"
                         << a->getName() << " raised its defense by " << m.getDefense() << "!\n"
                         << a->getName() << " deals " << damage << " damage!\n";
                    specialCount = 0;
                    a->boostDefense(m.getDefense());
                    d->takeDamage(damage);
                }
            }
    }

public:
    Battle(Creature* p, Creature* e, Item items[]) : player(p), enemy(e) {
        for (int i = 0; i < 3; i++) { // A for loop that pushes the three items into player and enemy turns.
            // This is another thing I added (eventually) after finding the program wasn't working with items.
            pItem.push_back(items[i]);
            eItem.push_back(items[i]);
        }
    }
    bool checkWinner() const {
        return player->getHealth() == 0 || enemy->getHealth() == 0;
    }

    void startBattle() {
        cout << "\n========== BATTLE START ==========\n"
             << player->getName() << " vs " << enemy->getName() << "\n";

        stack<int> turns;

        while (!checkWinner()) {
            while (!turns.empty()) turns.pop();

            if (player->getSpeed() >= enemy->getSpeed()) {
                turns.push(2);
                turns.push(1);
            } else {
                turns.push(1);
                turns.push(2);
            }

            while (!turns.empty() && !checkWinner()) {
                saveState();

                if (turns.top() == 1)
                    takeTurn(player, enemy, pDefending, eDefending, pSpecialCount, pItem); // Implementation of item vector, defending tracking, and special count into player turn.
                else
                    takeTurn(enemy, player, eDefending, pDefending, eSpecialCount, eItem); // Implementation of item vector, defending tracking, and special count into enemy turn.

                turns.pop();
            }

            cout << "\n" << player->getName() << " HP: "
                 << player->getHealth() << "/30\n"
                 << enemy->getName() << " HP: "
                 << enemy->getHealth() << "/30\n";
        }

        cout << "\n========== BATTLE END ==========\n"
             << (player->getHealth() > 0 ? player->getName() : enemy->getName())
             << " wins!\n";
    }
};

#endif
#endif //DEFINITELYNOTPLAGIARIZED_BATTLE_H
