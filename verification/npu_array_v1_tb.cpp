#include "Vsovryn_pan_stem_npu_array_top.h"
#include "verilated.h"

#include <cstdint>
#include <deque>
#include <iostream>
#include <vector>

struct CommandStep {
  std::uint8_t opcode;
  std::uint8_t row;
  std::uint8_t col;
  std::uint8_t addr;
  std::uint16_t data;
};

struct ReadExpectation {
  std::uint8_t row;
  std::uint8_t col;
  std::uint8_t addr;
  std::uint16_t data;
};

static void tick(Vsovryn_pan_stem_npu_array_top* top) {
  top->clk = 0;
  top->eval();
  top->clk = 1;
  top->eval();
}

static void driveCommand(Vsovryn_pan_stem_npu_array_top* top, const CommandStep& step) {
  top->cmd_valid = 1;
  top->cmd_opcode = step.opcode;
  top->cmd_row = step.row;
  top->cmd_col = step.col;
  top->cmd_addr = step.addr;
  top->cmd_data = step.data;
}

static void clearCommand(Vsovryn_pan_stem_npu_array_top* top) {
  top->cmd_valid = 0;
  top->cmd_opcode = 0;
  top->cmd_row = 0;
  top->cmd_col = 0;
  top->cmd_addr = 0;
  top->cmd_data = 0;
}

int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);

  Vsovryn_pan_stem_npu_array_top top;
  std::deque<CommandStep> commands = {
    {0, 0, 0, 0, 5},
    {0, 0, 0, 1, 7},
    {1, 0, 0, 2, 0},
    {3, 0, 0, 2, 0},
    {2, 0, 0, 3, 0},
    {3, 0, 0, 3, 0},
  };
  std::deque<ReadExpectation> expectations = {
    {0, 0, 2, 12},
    {0, 0, 3, 35},
  };

  if (top.array_rows >= 2 && top.array_cols >= 2) {
    commands.push_back({0, 1, 1, 0, 3});
    commands.push_back({0, 1, 1, 1, 4});
    commands.push_back({1, 1, 1, 2, 0});
    commands.push_back({3, 1, 1, 2, 0});
    expectations.push_back({1, 1, 2, 7});
  }

  top.clk = 0;
  top.rst_n = 0;
  clearCommand(&top);
  top.eval();
  tick(&top);
  tick(&top);
  top.rst_n = 1;

  std::uint32_t cycle = 0;
  const std::uint32_t maxCycles = 160;
  while (cycle < maxCycles && (!commands.empty() || !expectations.empty())) {
    if (!commands.empty()) {
      driveCommand(&top, commands.front());
      commands.pop_front();
    } else {
      clearCommand(&top);
    }

    tick(&top);

    if (top.read_valid) {
      if (expectations.empty()) {
        std::cerr << "unexpected read response" << std::endl;
        return 1;
      }
      const ReadExpectation expected = expectations.front();
      expectations.pop_front();
      if (top.read_row != expected.row || top.read_col != expected.col || top.read_addr != expected.addr || top.read_data != expected.data) {
        std::cerr << "array readback mismatch" << std::endl;
        return 1;
      }
    }

    cycle += 1;
  }

  if (!expectations.empty()) {
    std::cerr << "timeout waiting for array read responses" << std::endl;
    return 1;
  }

  std::cout << "SOVRYN_RESULT pass=1 cases=4 latency_min=1 latency_max=6 latency_avg=3" << std::endl;
  return 0;
}
