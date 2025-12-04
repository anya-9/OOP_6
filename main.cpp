#include "include/factory.h"
#include "include/npc.h"
#include <cstddef>
#include <iterator>
#include <string>

static int manual_id = 100;

std::string generate_manual_name(NpcType type) {
    std::string prefix;
    switch (type) {
        case DragonType:
            prefix = "dragon";
            break;
        case KnightType:
            prefix = "knight";
            break;
        case ToadType:
            prefix = "toad";
            break;
        default:
            prefix = "npc";
            break;
    }
    return prefix + "_" + std::to_string(manual_id++);
}

void print_with_indices(const set_t& array) {
    int idx = 0;
    for (const auto& npc : array) {
        std::cout << "[" << idx << "] ";
        npc->print();
        ++idx;
    }
}

int main() {
    set_t array;
    std::cout << " BALAGUR FATE 3 DUNGEON EDITOR\n\n";

    while(true) {
        std::cout << "MENU:\n";
        std::cout << "1. Add NPC\n";
        std::cout << "2. Generate 10 random NPC\n";
        std::cout << "3. Show all NPC\n";
        std::cout << "4. Save in file\n";
        std::cout << "5. Load from file\n";
        std::cout << "6. Global fight\n";
        std::cout << "7. Sparring: choose 2 NPC\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter your choice: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input!\n";
        }

        switch (choice) {
            case 1: {
                std::cout << "Type NPC (1=Dragon, 2=Knight, 3=Toad): ";
                int type;
                std::cin >> type;
                if (type < 1 || type > 3) {
                    std::cout << "Invalid input!\n";
                    break;
                }

                std::cout << "Name generated automatically";
                std::string name = generate_manual_name(static_cast<NpcType>(type));

                std::cout << "Coordinate x (0-500): ";
                int x;
                std::cin >> x;
                std::cout << "Coordinate y (0-500): ";
                int y;
                std::cin >> y;

                if (x < 0 || x > 500 || y < 0 || y > 500) {
                    std::cout << "Invalid coordinate x or y\n";
                    break;
                }

                auto npc = factory(static_cast<NpcType>(type), name, x, y);
                if (npc) {
                    array.insert(npc);
                    std::cout << "NPC added\n";
                }
                break;
            }

            case 2: {
                for (int i = 0; i < 10; ++i) {
                    NpcType type = NpcType(rand() % 3 + 1);
                    int x = rand() % 501;
                    int y = rand() % 501;
                    std::string name = "auto_" + std::to_string(rand());
                    array.insert(factory(type, name, x, y));
                }
                std::cout << "10 random NPC added\n";
                break;
            }

            case 3:
                if (array.empty()) {
                    std::cout << "There is no NPC\n";
                } else {
                    print_with_indices(array);
                }
                break;
            case 4:
                save(array, "npc.txt");
                std::cout << "Save in npc.txt\n";
                break;
            case 5:
                array = load("npc.txt");
                std::cout << "Load from npc.txt\n";
                break;
            case 6: {
                std::cout << "Distance fight (0-500): ";
                int dist;
                std::cin >> dist;
                if (dist < 0) {
                    dist = 0;
                }
                auto dead = fight(array, dist);
                for (const auto& d : dead) {
                    array.erase(d);
                }
                std::cout << "Killed: " << dead.size() << " NPC\n";
                break;
            }
            case 7: {
                if (array.size() < 2) {
                    std::cout << "Need 2 NPC\n";
                    break;
                }
                print_with_indices(array);
                std::cout << "Choose number of attacker: ";
                int idx1;
                std::cin >> idx1;
                std::cout << "Choose number of defender: ";
                int idx2;
                std::cin >> idx2;

                auto it1 = array.begin();
                auto it2 = array.begin();
                std::advance(it1, idx1);
                std::advance(it2, idx2);

                if (idx1 == idx2) {
                    std::cout << "You can not attack yourself\n";
                    break;
                }

                std::cout << "\n SPARRING \n";
                bool killed = (*it2)->accept(*it1);
                if (killed) {
                    std::cout << "Defender killed\n";
                    array.erase(it2);
                } else {
                    std::cout << "The attack did not kill the defender\n";
                }
                break;
            }
            case 0:  
                std::cout << "Exit ...\n";
                return 0;
            default: 
                std::cout << "Invalid input!\n";
                break;
        }
    }
    return 0;
}