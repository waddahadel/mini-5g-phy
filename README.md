# Mini-5G PHY Simulator & AI Verification Assistant

A weekend-sized C++17 + Python ML + FastMCP project designed to mirror cellular protocol verification workflows.

## Recommended Order to Complete the TODOs

1. **TODOs 1-8** (`src/phy_sim.cpp`): Build with `cmake -B build && cmake --build build` and test `./build/phy_sim --snr 12 --mod 16QAM`.
2. **TODOs 9-12** (`tests/test_phy_sim.cpp`): Run `ctest --test-dir build --output-on-failure`.
3. **TODO 13** (`scripts/run_sweep.sh`): Run `bash scripts/run_sweep.sh` to generate `data/phy_sweep.jsonl`.
4. **TODOs 14-15** (`ml/train_mcs.py`): Install Python deps (`pip install -r requirements.txt`) and run `python ml/train_mcs.py`.
5. **TODOs 16-18** (`mcp_server/server.py`): Run `fastmcp run mcp_server/server.py` and test it with an MCP client.
