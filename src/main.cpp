#include <iostream>

#include "args.hpp"
#include "simulation.hpp"

int main(int argc, char **argv) {
    try {
        SimulationConfig config = parseArgs(argc, argv);
        std::cout << "=== Nouvelle simulation concurrencielle ===\n";
        std::cout << "Capteurs: " << config.sensor_count
                  << (config.queue_mode == QueueMode::Bounded ? " | File bornee" : " | File dynamique") << '\n';
        std::cout << "Seuil satisfaction: " << config.satisfaction_threshold.count() << " ms\n";

        Simulation simulation(config);
        simulation.start();

        std::cout << "Appuyez sur ENTER pour arreter.\n";
        std::string line;
        std::getline(std::cin, line);

        simulation.stop();
        std::cout << "Simulation terminee.\n";
    } catch (const std::exception &ex) {
        std::cerr << "Erreur: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
