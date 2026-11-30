#ifndef DEFINITELYNOTPLAGIARIZED_SUBCREATURE_H
#define DEFINITELYNOTPLAGIARIZED_SUBCREATURE_H
#ifndef SUBCREATURE_H
#define SUBCREATURE_H
#include "Creature.h"

// INHERITANCE: SubCreature inherits the attributes and functions of Creature.
class SubCreature : public Creature {
private:
    string type;

public:
    SubCreature(string n, string t, int a, int d, int s,
                string attackName, int power, string defenseName,
                int defenseIncrease = 3,
                string healName = "",
                int recoverAmount = 6,
                string specialName = "")

        : Creature(n, a, d, s), type(t) {

        // Assign a healing move based on creature type.
        if (healName.empty()) {
            if (t == "Fire")
                healName = "Ember Rest";
            else if (t == "Grass")
                healName = "Photosynthesis";
            else if (t == "Water")
                healName = "Tidal Mend";
            else
                healName = "Recovery";
        }

        // Assign a special ability based on creature type.
        if (specialName.empty()) {
            if (t == "Fire")
                specialName = "Flames of Rebirth";
            else if (t == "Grass")
                specialName = "Roots From Below";
            else if (t == "Water")
                specialName = "Permafrost";
            else
                specialName = "Hybrid Special";
        }

        // Attack
        addMove(MoveSet(attackName, power, 0, 0));

        // Defense
        addMove(MoveSet(defenseName, 0, 0, defenseIncrease));

        // Healing
        addMove(MoveSet(healName, 0, recoverAmount, 0));

        // Special ability
        addMove(MoveSet(specialName, power, recoverAmount,
                        defenseIncrease));
    }

    // POLYMORPHISM: Overrides the parent's virtual function.
    string getSpecies() const override { return type; }
    // POLYMORPHISM: Provides an implementation of the parent's pure virtual function.+ SubCreature(string, string, int, int, int, string, int, string)
    void useSpecialAbility() override {
        cout << getName() << " uses its special ability!\n";
        heal(5);
    }
};

#endif
#endif //DEFINITELYNOTPLAGIARIZED_SUBCREATURE_H
