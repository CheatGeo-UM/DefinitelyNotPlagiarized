#ifndef DEFINITELYNOTPLAGIARIZED_BATTLE_H
#define DEFINITELYNOTPLAGIARIZED_BATTLE_H
#ifndef BATTLE_H
#define BATTLE_H

#include <list>
#include <stack>
#include "Creature.h"
#include "BattleState.h"

// ENCAPSULATION: Battle's internal data is private.
class Battle {
private:
    // POLYMORPHISM: Base-class pointers can reference derived SubCreature objects.
    Creature* player;
    Creature* enemy;
    bool pDefending = false, eDefending = false;
    int pSpecialCount = 0, eSpecialCount = 0;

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

    void takeTurn(Creature* a, Creature* d, bool& defensive, bool& defending, int& specialCount) {
        const auto& moves = a->getMoves();
        int choice;
        specialCount++;
        defensive = false;
        cout << "\n" << a->getName() << "'s turn!\n"
             << "1. " << moves[0].getName() << " (Attack)\n"
             << "2. " << moves[1].getName() << " (Defend)\n"
             << "3. " << moves[2].getName() << " (Heal)\n"
             << "4. " << moves[3].getName() << " (Special)\n"
             << "Choose: ";

        while (!(cin >> choice) || (choice != 1 && choice != 2 && choice != 3 && choice != 4) || (choice == 4 && specialCount < 5)) {
            cin.clear();
            cin.ignore(10000, '\n');
            if (choice == 4 && specialCount < 5) {
                cout << "You have " << 5 - specialCount << " turns left before the special ability can be used.\n"
                     << "Enter 1, 2, 3, or 4: ";
            }
            else
                cout << "Enter 1, 2, 3, or 4: ";
        }

        MoveSet m = moves[choice - 1];

        cout << a->getName() << " uses " << m.getName() << "!\n";
        if (choice == 1) {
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
            a->boostDefense(m.getDefense());
            defensive = true;
            cout << a->getName() << " raised its defenses!\n";
        }
        else if (choice == 3) {
            int recover = m.getHeal();
            cout << a->getName() << " recovered " << recover << " health!\n";
            a->heal(recover);
        }
        else if (choice == 4) {
            int recover;
            int damage;
            if (a->getSpecies() == "Fire" ) {
                d->boostDefense(m.getDefense() * -2);
                damage = a->getAttack() + m.getAttack() - d->getDefense() / 2;
                recover = m.getHeal() * 2;
                if (damage <= 0) damage = 1;
                if (effective(a->getSpecies(), d->getSpecies())) {
                    damage *= 2;
                    cout << "Super effective!\n";
                }
                cout << a->getName() << " used it's special ability Flames of Rebirth!\n"
                     << a->getName() << " recovered " << recover << " health!\n"
                     << d->getName() << " lost some defense!\n";
                specialCount = 0;
                a->heal(recover);
                d->takeDamage(damage);
            }
            if (a->getSpecies() == "Grass" ) {
                eDefending = false;
                damage = a->getAttack() + m.getAttack();
                if (damage <= 0) damage = 1;
                cout << a->getName() << " used its special ability Roots From Below!\n"
                     << a->getName() << " ignores " << d->getName()  << "'s defense!\n";
                specialCount = 0;
                d->takeDamage(damage);
            }
            if (a->getSpecies() == "Water" ) {
                damage = a->getAttack() + m.getAttack() - d->getDefense() / 2;
                defensive = true;
                if (damage <= 0) damage = 1;
                if (effective(a->getSpecies(), d->getSpecies())) {
                    damage *= 2;
                    cout << "Super effective!\n";
                }
                cout << a->getName() << " used its special ability Permafrost and prepared its guard!\n"
                     << a->getName() << " raised its defense by " << m.getDefense() << "!\n"
                     << a->getName() << " deals " << damage << " damage!\n";
                specialCount = 0;
                a->boostDefense(m.getDefense());
                d->takeDamage(damage);
            }
        }
    }

public:
    Battle(Creature* p, Creature* e) : player(p), enemy(e) {}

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
                    takeTurn(player, enemy, pDefending, eDefending, pSpecialCount);
                else
                    takeTurn(enemy, player, eDefending, pDefending, eSpecialCount);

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