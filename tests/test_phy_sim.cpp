#include "phy_sim.hpp"
#include <gtest/gtest.h>

TEST(PhySimTest, QpskRoundTripNoNoise) {
    std::vector<uint8_t> bits = {0, 0, 0, 1, 1, 0, 1, 1};
    // TODO 9: Call phy::modulate then phy::demodulate with Modulation::QPSK
    // and verify EXPECT_EQ(rx_bits, bits).
}

TEST(PhySimTest, Qam16RoundTripNoNoise) {
    std::vector<uint8_t> bits = {0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1};
    // TODO 10: Call phy::modulate then phy::demodulate with Modulation::QAM16
    // and verify EXPECT_EQ(rx_bits, bits).
}

TEST(PhySimTest, HighSnrHasZeroBler) {
    phy::SimConfig cfg;
    cfg.snr_db = 30.0; // Very quiet room
    cfg.mod = phy::Modulation::QAM16;
    cfg.num_blocks = 200;

    // TODO 11: Run phy::run_simulation(cfg) and verify:
    // EXPECT_DOUBLE_EQ(res.residual_bler, 0.0);
    // EXPECT_DOUBLE_EQ(res.avg_harq_tx, 1.0);
}

TEST(PhySimTest, HarqReducesResidualBler) {
    // TODO 12: Run two simulations at the same moderate SNR (e.g., 10.0 dB, 16QAM):
    // one with max_harq_tx = 1, and one with max_harq_tx = 4.
    // Verify EXPECT_LT(res_harq4.residual_bler, res_harq1.residual_bler).
}
