#include "phy_sim.hpp"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    phy::SimConfig cfg;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--snr" && i + 1 < argc) cfg.snr_db = std::stod(argv[++i]);
        else if (arg == "--mod" && i + 1 < argc) {
            std::string m = argv[++i];
            cfg.mod = (m == "16QAM" || m == "16qam") ? phy::Modulation::QAM16 : phy::Modulation::QPSK;
        }
        else if (arg == "--blocks" && i + 1 < argc) cfg.num_blocks = std::stoi(argv[++i]);
        else if (arg == "--max-harq" && i + 1 < argc) cfg.max_harq_tx = std::stoi(argv[++i]);
        else if (arg == "--seed" && i + 1 < argc) cfg.seed = static_cast<uint32_t>(std::stoul(argv[++i]));
    }

    std::cout << phy::to_json(phy::run_simulation(cfg)) << "\n";
    return 0;
}
