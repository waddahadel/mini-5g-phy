#include "../include/phy_sim.hpp"

#include <cmath>
#include <complex>
#include <cstdint>
#include <iomanip>
#include <random>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace phy {

namespace {
constexpr double kInvSqrt2 = 0.7071067811865475; // Normalizes QPSK power to 1.0
constexpr double kInvSqrt10 =
    0.31622776601683794; // Normalizes 16-QAM power to 1.0
constexpr double kSqrt10 = 3.1622776601683795;

// Helper for 16-QAM: converts 2 bits into one of 4 signal levels (-3, -1, +1,
// +3)
double map_2bits_to_pam4(uint8_t b0, uint8_t b1) {
  if (b0 == 0 && b1 == 0)
    return -3.0;
  if (b0 == 0 && b1 == 1)
    return -1.0;
  if (b0 == 1 && b1 == 1)
    return 1.0;
  return 3.0;
}

void demap_pam4_to_2bits(double val, uint8_t &b0, uint8_t &b1) {
  if (val < -2.0) {
    b0 = 0;
    b1 = 0;
  } else if (val < 0.0) {
    b0 = 0;
    b1 = 1;
  } else if (val < 2.0) {
    b0 = 1;
    b1 = 1;
  } else {
    b0 = 1;
    b1 = 0;
  }
}
} // namespace

std::vector<std::complex<double>> modulate(const std::vector<uint8_t> &bits,
                                           Modulation mod) {
  const int bps = static_cast<int>(mod);
  if (bits.size() % bps != 0) {
    throw std::invalid_argument(
        "Bit vector length must be a multiple of bits per symbol.");
  }

  std::vector<std::complex<double>> symbols;
  symbols.reserve(bits.size() / bps);

  if (mod == Modulation::QPSK) {
    for (size_t i = 0; i < bits.size(); i += 2) {
      double re = (bits[i] == 0) ? -1.0 : 1.0;
      double im = (bits[i + 1] == 0) ? -1.0 : 1.0;
      symbols.emplace_back(re * kInvSqrt2, im * kInvSqrt2);
    }
  } else {
    for (size_t i = 0; i < bits.size(); i += 4) {
      double re = map_2bits_to_pam4(bits[i], bits[i + 1]);
      double im = map_2bits_to_pam4(bits[i + 2], bits[i + 3]);
      symbols.emplace_back(re * kInvSqrt10, im * kInvSqrt10);
    }
  }

  return symbols;
}

std::vector<uint8_t>
demodulate(const std::vector<std::complex<double>> &symbols, Modulation mod) {
  std::vector<uint8_t> bits;
  bits.reserve(symbols.size() * static_cast<int>(mod));

  if (mod == Modulation::QPSK) {
    for (const auto &s : symbols) {
      bits.push_back(s.real() >= 0.0 ? 1 : 0);
      bits.push_back(s.imag() >= 0.0 ? 1 : 0);
    }
  } else {
    for (const auto &s : symbols) {
      uint8_t b0, b1, b2, b3;
      demap_pam4_to_2bits(s.real() * kSqrt10, b0, b1);
      demap_pam4_to_2bits(s.imag() * kSqrt10, b2, b3);
      bits.push_back(b0);
      bits.push_back(b1);
      bits.push_back(b2);
      bits.push_back(b3);
    }
  }

  return bits;
}

SimResult run_simulation(const SimConfig &cfg) {
  std::mt19937 rng(cfg.seed);
  std::uniform_int_distribution<int> bit_dist(0, 1);

  // Convert SNR from dB to linear scale and compute Gaussian noise std dev
  const double snr_linear = std::pow(10.0, cfg.snr_db / 10.0);
  const double noise_std = std::sqrt(1.0 / (2.0 * snr_linear));
  std::normal_distribution<double> awgn(0.0, noise_std);

  int initial_failures = 0;
  int residual_failures = 0;
  long long total_transmissions = 0;

  std::vector<uint8_t> tx_bits(cfg.bits_per_block);

  for (int blk = 0; blk < cfg.num_blocks; ++blk) {
    // Generate random message bits
    for (auto &b : tx_bits) {
      b = static_cast<uint8_t>(bit_dist(rng));
    }

    const auto tx_syms = modulate(tx_bits, cfg.mod);
    std::vector<std::complex<double>> combined_rx(tx_syms.size(), {0.0, 0.0});
    bool crc_pass = false;

    // TODO 7: Implement the HARQ retransmission loop:
    // Loop `attempt` from 1 to cfg.max_harq_tx:
    //   1. Increment `total_transmissions`.
    //   2. For each symbol, add complex AWGN noise:
    //   std::complex<double>(awgn(rng), awgn(rng))
    //      and accumulate it into `combined_rx[i]` (Chase Combining).
    //   3. Create an `avg_rx` vector where avg_rx[i] = combined_rx[i] /
    //   attempt.
    //   4. Demodulate `avg_rx` into `rx_bits`.
    //   5. If `rx_bits == tx_bits`, set `crc_pass = true` and break.
    //   6. Otherwise, if `attempt == 1`, increment `initial_failures`.

    if (!crc_pass) {
      ++residual_failures;
    }
  }

  // TODO 8: Populate and return `SimResult`:
  // - initial_bler = initial_failures / num_blocks
  // - residual_bler = residual_failures / num_blocks
  // - avg_harq_tx = total_transmissions / num_blocks
  // - spectral_eff = bits_per_symbol * (1.0 - residual_bler) / avg_harq_tx
  SimResult res;
  res.snr_db = cfg.snr_db;
  res.modulation = (cfg.mod == Modulation::QPSK) ? "QPSK" : "16QAM";
  res.total_blocks = cfg.num_blocks;
  res.failed_blocks = residual_failures;
  return res;
}

std::string to_json(const SimResult &res) {
  std::ostringstream oss;
  oss << std::fixed << std::setprecision(4) << "{"
      << "\"snr_db\":" << res.snr_db << ","
      << "\"modulation\":\"" << res.modulation << "\","
      << "\"total_blocks\":" << res.total_blocks << ","
      << "\"failed_blocks\":" << res.failed_blocks << ","
      << "\"initial_bler\":" << res.initial_bler << ","
      << "\"residual_bler\":" << res.residual_bler << ","
      << "\"avg_harq_tx\":" << res.avg_harq_tx << ","
      << "\"spectral_eff\":" << res.spectral_eff << "}";
  return oss.str();
}

} // namespace phy
