#ifndef SIMULATION
#define SIMULATION

#include "SnakeSubclasses/Level.hpp"
#include "SnakeSubclasses/Player.hpp"
#include "SnakeSubclasses/Snake.hpp"
#include "validate_arg/module_cli.hpp"

class SnazeSimulation {
private:
  enum states {
    STARTING = 0,
    WELCOME,
    LOAD_LEVEL,
    THINKING,
    RUNNING,
    CRASHED,
    LEVEL_UP,
    EATING,
    WON,
    LOST,
    END
  };

  states Snaze_state;
  Level Game_level;
  Player Game_Player;
  Snake Game_Snake;
  int LevelIdx = 0;

  int game_fps;
  std::string player_type;

  std::pair<int, int> CurrentFood = {100, 100};

  int Score = 0;

public:
/**
   * @brief Initializes the simulation with the parsed CLI options, loads levels, and sets the initial state to STARTING.
   * @param options Configuration options parsed from the command line (input file, FPS, lives, food, and player type).
   */
  void initialize(RunningOptions options);
/**
   * @brief Processes user input and state-specific setup events.
   * @details Waits for <ENTER> in interactive pause states (WELCOME, CRASHED, LEVEL_UP, LOST),
   *          spawns the snake and generates food in LOAD_LEVEL, and triggers backtracking pathfinding in THINKING.
   */
  void process_events();
/**
   * @brief Advances the simulation logic and handles transitions between game states.
   * @details Moves the snake in RUNNING, detects collisions and food consumption, updates score and lives,
   *          and manages level progression, win, and loss conditions.
   */
  void update();
/**
   * @brief Renders the current game screen, status messages, and maze board to the terminal according to the active state.
   * @details Also enforces the configured frame rate (game_fps) delay during the RUNNING state.
   */
  void render();
/**
   * @brief Checks whether the simulation has reached the END state.
   * @return true if Snaze_state is states::END; false otherwise.
   */
  bool is_over();
/**
   * @brief Updates the player's score by adding 5 points multiplied by the snake's current size.
   */
  void update_score();
/**
   * @brief Prints the HUD (lives, score, food eaten) and the current level grid, including walls, snake, and food.
   */
  void PrintCurrentLevel();
  /**
   * @brief Advances the simulation to the next level.
   */
  void NextLevel();
  /**
   * @brief Prints the victory banner displayed when the player wins the game.
   */
  void PrintWon();
/**
   * @brief Randomly generates a valid food pellet position in an empty cell not occupied by the snake.
   * @param idx Index of the level where the food will be placed.
   * @return Coordinates (row, column) of the newly generated food pellet.
   */
  std::pair<int, int> generate_food(size_t idx);
};

#endif
