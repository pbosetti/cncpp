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

struct FsmData {
  string program_file;
  unique_ptr<cncpp::Program> program;
  unique_ptr<cncpp::Machine> machine;
  unique_ptr<cncpp::Timer<double_d, false>> timer;
};



int main(int argc, const char *argv[]) {
  if (argc < 2) {
    cerr << "Usage: " << argv[0] << " <program.g> [machine.toml]" << endl;
    exit(EXIT_FAILURE);
  }

  string program_file = argv[1];
  string machine_file = "tcp://localhost:9092";

  if (argc > 2) {
    machine_file = argv[2];
  }

  FsmData data{
    .program_file = program_file,
    .machine = make_unique<cncpp::Machine>(machine_file)
  };

  double_d timer_interval(data.machine->tq());
  double_d timer_max_interval(data.machine->tq_max());
  data.timer = make_unique<cncpp::Timer<double_d, false>>(timer_interval, timer_max_interval);
  data.timer->start();

  // Running the FSM
  auto fsm = cncpp::FiniteStateMachine(&data);
  fsm.set_timing_function([&]() {
    try {
      data.timer->wait_throw();
    } catch (const cncpp::TimerError &e) {
      cerr << "Timer error: " << e.what() << endl;
    }
  });

  fsm.run([&](FsmData &d) {
    // put here everything you want to do at each iteration
  });

  cerr << "Program execution completed." << endl;
 
}