#ifndef DEFINITELYNOTPLAGIARIZED_BATTLEINTERFACE_H
#define DEFINITELYNOTPLAGIARIZED_BATTLEINTERFACE_H
#ifndef BATTLEINTERFACE_H
#define BATTLEINTERFACE_H

#include "SubCreature.h"
#include "Battle.h"

class BattleInterface {// Stephen Schisler note: This file, the explonation file (to add what I have done and found so far), and the cmake list (so it would work on my computer) are the only files that I have touched.
private:
    // ARRAY: Provides the three available creature choices.
    SubCreature creatures[5] = {
        {"Flamelit", "Fire", 18, 12, 16, "Flame Burst", 6, "Flame Shield"},
        {"Leafling", "Grass", 14, 18, 12, "Vine Strike", 5, "Nature Guard"},
        {"Aquafin", "Water", 16, 14, 18, "Water Jet", 7, "Aqua Shield"},
        {"Merged1", "None1", 16, 16, 16, "Attack1", 7, "Defence1"},
        {"Merged2", "None2", 16, 16, 16, "Attack2", 7, "Defence2"}
    };// extra 2 slots now are being replaced correctly, and it doesn't crash, but the merged creatures stats and names are being overwritten again somewhere

    bool hasMerged = false; //  a new private member variable, because I don't know how else to ge this value to not reset upon having the 2nd player get their turn to pick a creature


    SubCreature* chooseCreature(int player) {
        int choice = 0;
        int iteration = 0;


        if (hasMerged == true) {
            iteration +=1;
            hasMerged = false;
        }

        cout << "\nPlayer " << player << ", choose your creature:\n";

        for (int i = 0; i < 3; i++) {
            cout << i + 1 << ". " << creatures[i].getName()
                 << " (" << creatures[i].getSpecies() << ")"
                 << " | HP: 30"
                 << " | Attack: " << creatures[i].getAttack()
                 << " | Defense: " << creatures[i].getDefense()
                 << " | Speed: " << creatures[i].getSpeed() << "\n";
        }

        // Merge Option display text goes here when selecting 4 (choosing this will redirect to a new function)
        cout << "4. Merge: Pick 2 of the above creatures and fuse them together to get a new creature\n";

        cout << "Choice: ";


        while (!(cin >> choice) || choice < 1 || choice > 4) { // will either be changed to choice > 4 or choice >= 3.
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Enter 1, 2, 3, or 4: ";
        }

        if (choice == 4) {
            // call for the new Murging Function
            mergeCreatures(player, iteration);
            hasMerged = true;
            return &creatures[choice + iteration - 1]; // weird things happening here, come back later
            // keeps iterating too early, too late, or not at all.
        }// in this current spot, it never triggers.
        else {
        return &creatures[choice - 1];
        }
    }

    void mergeCreatures(int player, int &iteration) { // Simpler version just for now (unless time isn't very favorable)
        int choice = 0;
        std::string firstCreature, secondCreature, mergedCreature;


        std::string Type, attackName, defenseName;
        int attackStat, defenseStat, speedStat, movePower;

        cout << "Player "<< player << ", You have chosen to merge two creatures.\n";
        cout << "The first creature you chose will determine their type, attack stat, and attacking move.\n";

        //for the 1st creature
        cout << "\nPlayer " << player << ", choose your 1st merging creature:\n";

        for (int i = 0; i < 3; i++) {
            cout << i + 1 << ". " << creatures[i].getName() // might try to add these to other parts of the function if I have time
                 << " (" << creatures[i].getSpecies() << ")"
                 << " | HP: 30"
                 << " | Attack: " << creatures[i].getAttack()
                 << " | Defense: " << creatures[i].getDefense()
                 << " | Speed: " << creatures[i].getSpeed() << "\n";
        }


        cout << "Choice: ";


        while (!(cin >> choice) || choice < 1 || choice > 3) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Enter 1, 2, or 3: ";
        }

        if (choice == 1) { // reminder: merged creature 1 is in index 3
            firstCreature = "Flame";
            // the slots that the 1st creature change per entery is indexes 1, 2, 5, and 6
            Type = "Fire";
            attackStat = 18;
            attackName = "Flame Burst";
            movePower = 6;
        }
        else if (choice == 2) {
            firstCreature = "Leaf";
            Type = "Grass";
            attackStat = 14;
            attackName = "Vine Strike";
            movePower = 5;
        }
        else if (choice == 3) {
            firstCreature = "Aqua";
            Type = "Water";
            attackStat = 16;
            attackName = "Water Jet";
            movePower = 7;
        }

        //for the 2nd creature
        cout << "The second creature you chose will determine their defence stat, defending move, and speed stat.\n";
        cout << "\nPlayer " << player << ", choose your 2nd merging creature:\n";

        for (int i = 0; i < 3; i++) {
            cout << i + 1 << ". " << creatures[i].getName()
                 << " (" << creatures[i].getSpecies() << ")"
                 << " | HP: 30"
                 << " | Attack: " << creatures[i].getAttack()
                 << " | Defense: " << creatures[i].getDefense()
                 << " | Speed: " << creatures[i].getSpeed() << "\n";
        }


        cout << "Choice: ";


        while (!(cin >> choice) || choice < 1 || choice > 3) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Enter 1, 2, or 3: ";
        }

        if (choice == 1) { // reminder: merged creature 1 is in index 3, and the second is index 4 (the index directly after the 1st merged creture)
            secondCreature = "lit";
            // the slots that the 2nd creature change per entery is indexes 3, 4, and 7
            defenseStat = 12;
            speedStat = 16;
            defenseName = "Flame Shield";
        }
        else if (choice == 2) {
            secondCreature = "ling";
            defenseStat = 18;
            speedStat = 12;
            defenseName = "Nature Guard";
        }
        else if (choice == 3) {
            secondCreature = "fin";
            defenseStat = 14;
            speedStat = 18;
            defenseName = "Aqua Shield";
        }

        mergedCreature = firstCreature + secondCreature;

        creatures[3+iteration] = {mergedCreature, Type, attackStat, defenseStat, speedStat, attackName, movePower, defenseName};
        //iteration += 1;
    }

public:
    void start() {
        cout << "===== BATTLE SIMULATOR =====\n";

        // Independent creature choices for each player
        SubCreature playerCreatures[5] = {// testing this to see if this is responsible for the crashing issue after both players pick to use merged creatures
            creatures[0], creatures[1], creatures[2], creatures[3], creatures[4]
        };// program still works the same as before without using the merge mechanic (minus some text changes)
        SubCreature enemyCreatures[5] = {
            creatures[0], creatures[1], creatures[2], creatures[3], creatures[4]
        };// this ALMOST works with the merge mechanic, but the entries are being overwritten somewhere, and I just can't seem to find them. some assistance to find them would be greatly appreciated

        SubCreature* p = chooseCreature(1);
        int pIndex = p - creatures;

        SubCreature* e = chooseCreature(2);
        int eIndex = e - creatures;

        // Give each player an independent creature object
        SubCreature player = playerCreatures[pIndex];
        SubCreature enemy = enemyCreatures[eIndex];

        Battle battle(&player, &enemy);
        battle.startBattle();
    }
};

#endif


#endif //DEFINITELYNOTPLAGIARIZED_BATTLEINTERFACE_H
