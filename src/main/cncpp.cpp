/*
   ____ _   _  ____ ____  ____  
  / ___| \ | |/ ___|  _ \|  _ \ 
 | |   |  \| | |   | |_) | |_) |
 | |___| |\  | |___|  __/|  __/ 
  \____|_| \_|\____|_|   |_|    
                                
Main executable
*/

#include "../machine.hpp"
#include "../program.hpp"
#include "../fsm.hpp"
#include "../timer.hpp"
#include <iostream>

using namespace std;
using double_d = std::chrono::duration<double>;

// Data structure that collects all object (as smart pointers) to be used by the
// FSM. This is passed to the state and transition functions, so they can access
// the objects and their methods.
struct FsmData {
  string program_file;
  unique_ptr<cncpp::Program> program;
  unique_ptr<cncpp::Machine> machine;
  unique_ptr<cncpp::Timer<double_d, false>> timer;
  data_t t_tot = 0;
  data_t t_blk = 0;
};



int main(int argc, const char *argv[]) {
  // Initializations ===========================================================
  // Check command line arguments
  if (argc < 2) {
    cerr << "Usage: " << argv[0] << " <program.g> [machine.toml]" << endl;
    exit(EXIT_FAILURE);
  }

  // Initialize file paths and FSM data
  string program_file = argv[1];
  string machine_file = "tcp://localhost:9092";
  if (argc > 2) {
    machine_file = argv[2];
  }

  // Create the FSM data structure and initialize its members
  FsmData data{
    .program_file = program_file,
    .machine = make_unique<cncpp::Machine>(machine_file)
  };
  // TODO: Initialize data.machine->agent() and connect to MADS

  // Setup Timer class with the machine's time quantum and maximum time quantum
  double_d timer_interval(data.machine->tq());
  double_d timer_max_interval(data.machine->tq_max());
  // Timer template parameters: Unit = double_d, EnableStats = false
  data.timer = make_unique<cncpp::Timer<double_d, false>>(timer_interval, timer_max_interval);
  data.timer->start(); // Start counting time

  // Running the FSM ===========================================================
  // Create a FSM instance with the FsmData structure and set the timing
  // function to wait for the next tick
  auto fsm = cncpp::FiniteStateMachine(&data);
  fsm.set_timing_function([&]() {
    try {
      data.timer->wait_throw();
    } catch (const cncpp::TimerError &e) {
      cerr << "Timer error: " << e.what() << endl;
    }
  });

  // Run the FSM. Optionally pass a lambda function to perform operations at
  // each iteration of the FSM loop (mostly during debugging). The lambda
  // function receives a reference to the FsmData structure.
  try {
    fsm.run([&](FsmData &d) {
      // put here everything you want to do at each iteration
    });
  } catch (const runtime_error &e) {
    cerr << "FSM error: " << e.what() << endl;
  }

  cerr << "Program execution completed." << endl;
 
}