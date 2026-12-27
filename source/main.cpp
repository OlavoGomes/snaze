/**!
 *  This program implements the Snake simulation.
 *  @author Selan R. dos Santos
 */

#include "./validate_arg/module_cli.hpp"
#include "simulation.hpp"

int main(int argc, char *argv[]) {
  if (argc == 1) {
    usage();
  }
  SnazeSimulation Game;
  RunningOptions options = parse_cli_arguments(argc, argv);
  // SnazeSimulation is a singleton.
  Game.initialize(options);
  // The Game Loop.
  while (not Game.is_over()) {
    Game.process_events();
    Game.update();
    Game.render();
  }
  return 0;
}
