#pragma once

#include <complex>
#include <cstdint>
#include <string>
#include <vector>

namespace phy {

enum class Modulation {
    QPSK = 2,   // 2 bits per symbol (slower, more reliable)
    QAM16 = 4   // 4 bits per symbol (faster, more fragile)
};

struct SimConfig {
    double snr_db = 10.0;
    Modulation mod = Modulation::QPSK;
    int num_blocks = 1000;
    int bits_per_block = 256;
    int max_harq_tx = 4;
    uint32_t seed = 42;
};

struct SimResult {
    double snr_db = 0.0;
    std::string modulation;
    int total_blocks = 0;
    int failed_blocks = 0;
    double initial_bler = 0.0;
    double residual_bler = 0.0;
    double avg_harq_tx = 0.0;
    double spectral_eff = 0.0;
};

std::vector<std::complex<double>> modulate(const std::vector<uint8_t>& bits, Modulation mod);
std::vector<uint8_t> demodulate(const std::vector<std::complex<double>>& symbols, Modulation mod);
SimResult run_simulation(const SimConfig& cfg);
std::string to_json(const SimResult& res);

}  // namespace phy
