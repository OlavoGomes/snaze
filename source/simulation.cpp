#include "simulation.hpp" 
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <utility>

void SnazeSimulation::update_score() { Score += 5 * Game_Snake.getSnakeSize(); }


void SnazeSimulation::PrintWon(){
  std::cout << R"(+------------------------------+
|   CONGRATULATIONS, you WON!  |
|      Thanks for Playing!     |
+------------------------------+)" << "\n";
}

void SnazeSimulation::PrintCurrentLevel() {
  if (Game_level.total_levels() == 0)
    return;
  Level_map Current = Game_level.get_level(LevelIdx);

  std::cout << "Lives: ";
  for (int i = 0; i < Game_Snake.GetLL(); i++)
    std::cout << "♥";
  if (Game_Snake.GetLL() < Game_Snake.GetLT()) {
    int LifesLost = Game_Snake.GetLT() - Game_Snake.GetLL();
    for (int i = 0; i < LifesLost; i++)
      std::cout << "♡";
  }
  std::cout << " | Score: " << Score;
  std::cout << "     | Food eaten: " << Game_Snake.GetFT() - Game_Snake.GetFL()
            << "  of " << Game_Snake.GetFT();
  std::cout << "\n-------------------------------------------------------";

  for (int i = 0; i < Current.Lines; i++) {
    std::cout << "\n";
    if(i == Current.Lines/2 and Snaze_state == states::WON){
      PrintWon();
      i += 4;
      if(i >= Current.Lines) break;
    }
    for (int j = 0; j < Current.Columns; j++) {
      std::pair<int,int> Act = {i,j};
      if (Current.Matrix[i][j] == '#')
        std::cout << "█";
      else if (Act == Game_Snake.head() and Snaze_state == states::CRASHED) std::cout << "☠︎︎";
      else if (Act == Current.Spawn and
               Snaze_state == states::WELCOME)
        std::cout << '*';
      else if (Snaze_state != states::WELCOME and
               Act == Game_Snake.head()) {
        if (Game_Snake.GetCurDir() == Directions::UP)
          std::cout << "⌄";
        else if (Game_Snake.GetCurDir() == Directions::LEFT)
          std::cout << "›";
        else if (Game_Snake.GetCurDir() == Directions::DOWN)
          std::cout << "⌃";
        else if (Game_Snake.GetCurDir() == Directions::RIGHT)
          std::cout << "‹";
      } else if (Snaze_state != states::WELCOME and Game_Snake.InBody(Act))
        std::cout << "●";
      else if (Act == CurrentFood) {
        std::cout << "𓆣";
      } else if (Current.Matrix[i][j] == '.' or Current.Matrix[i][j] == ' ' or Current.Matrix[i][j] == '&')
        std::cout << " ";
    }
  }
  std::cout << "\n-------------------------------------------------------\n";
}

bool SnazeSimulation::is_over() { return (Snaze_state == states::END); }

void SnazeSimulation::initialize(RunningOptions options) {
  Game_level.Input_File(options.input_level_file);

  game_fps = options.fps;
  player_type = options.playertype;

  Game_Snake.GetGameInfo(options.lives, options.food);
  Snaze_state = states::STARTING;
}

void SnazeSimulation::process_events() {
  if (Snaze_state == states::WELCOME or Snaze_state == states::CRASHED or Snaze_state == states::LEVEL_UP or Snaze_state == states::LOST) {
    std::string X;
    std::getline(std::cin, X);
  } else if (Snaze_state == states::LOAD_LEVEL) {
    Level_map current_level = Game_level.get_level(LevelIdx);
    Game_Snake.spawn(current_level.Spawn);
    CurrentFood = generate_food(LevelIdx);
    Game_Snake.ResetFoods();
  } else if (Snaze_state == states::THINKING) {
    Level_map current_level = Game_level.get_level(LevelIdx);
    if (player_type == "backtracking") {
      Game_Player.callSolution(current_level,Game_Snake,CurrentFood);
    }
  }
}

void SnazeSimulation::update() {
  if (Snaze_state == states::STARTING)
    Snaze_state = states::WELCOME;
  else if (Snaze_state == states::WELCOME) {
    Snaze_state = states::LOAD_LEVEL;
    LevelIdx = 0;

  } else if (Snaze_state == states::LOAD_LEVEL) {
    Snaze_state = states::THINKING;

  } else if (Snaze_state == states::THINKING) {
    Snaze_state = states::RUNNING;

  } else if (Snaze_state == states::RUNNING) {
    Level_map current_level = Game_level.get_level(LevelIdx);
    Directions next_move = Game_Player.next_move(current_level, Game_Snake);
    std::pair<int, int> next_position;
    if (next_move == UP) {
      next_position = {Game_Snake.head().first - 1, Game_Snake.head().second};
    } else if (next_move == DOWN) {
      next_position = {Game_Snake.head().first + 1, Game_Snake.head().second};
    } else if (next_move == LEFT) {
      next_position = {Game_Snake.head().first, Game_Snake.head().second - 1};
    } else {
      next_position = {Game_Snake.head().first, Game_Snake.head().second + 1};
    }

    if (current_level.Matrix[next_position.first][next_position.second] ==
            '#' or
        current_level.Matrix[next_position.first][next_position.second] ==
            '.' or
        Game_Snake.InBody(next_position)) {
      Snaze_state = states::CRASHED;
      Game_Snake.LifeLost();
    } else if (next_position == CurrentFood) {
      Game_Snake.move(next_move, true);
      Snaze_state = states::EATING;
    } else {
      Game_Snake.move(next_move, false);
      if(player_type == "backtracking" and Game_Player.EmptySolution()) Snaze_state = states::THINKING;
    }
  } else if (Snaze_state == states::CRASHED) {
      if(Game_Snake.GetLL() == 0) Snaze_state = states::LOST;
      else Snaze_state = states::LOAD_LEVEL;
  } else if (Snaze_state == states::EATING) {
    Game_Snake.FoodEaten();
    update_score(); // tem q fazer ainda, vou deixar como somando 5*cobra.size()
    if (Game_Snake.GetFL() == 0) {
      Snaze_state = states::LEVEL_UP;
    } else {
      CurrentFood = generate_food(LevelIdx);
      Snaze_state = states::THINKING;
    }
  }
  else if (Snaze_state == states::LEVEL_UP){
    
    if (LevelIdx + 1 < Game_level.total_levels()){
      LevelIdx++;
      Snaze_state = states::LOAD_LEVEL;
    }
    else Snaze_state = states::WON;
  }
  else if (Snaze_state == states::LOST or Snaze_state == states::WON) Snaze_state = states::END;
}

void SnazeSimulation::render() {
  if (Snaze_state == states::WELCOME) {
    std::cout << R"( ---> Welcome to the classic Snake Game  <---
      copyright DIMAP/UFRN 2017-2023
-------------------------------------------------------
  Levels loaded: )"
              << Game_level.total_levels()
              << " | Snake lives: " << Game_Snake.GetLL()
              << " | Apples to eat: " << Game_Snake.GetFL()
              << "\nClear all levels to win the game. Good luck!!!\n"
              << "-------------------------------------------------------\n"
              << ">>> Press <ENTER> to start the game!\n";
    PrintCurrentLevel();
  } else if (Snaze_state == states::THINKING) {
    PrintCurrentLevel();
  } else if (Snaze_state == states::RUNNING) {
    PrintCurrentLevel();
    std::this_thread::sleep_for(std::chrono::milliseconds(1000 / game_fps));
  }
  else if (Snaze_state == states::CRASHED){
    std::cout << ">>> Press <ENTER> to try again.\n";

    PrintCurrentLevel();
  }
  else if (Snaze_state == states::LEVEL_UP){
    std::cout << ">>> Press <ENTER> to start next level!\n";
    PrintCurrentLevel();
  }
  else if (Snaze_state == states::LOST){
    std::cout << ">>> You Lost! Press <ENTER> to end the program";
    PrintCurrentLevel();
  }
  else if(Snaze_state == states::WON){
    PrintCurrentLevel();
  }
}

std::pair<int, int> SnazeSimulation::generate_food(size_t idx) {

  Level_map current_level = Game_level.get_level(idx);
  while (true) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> distrib(0, current_level.Columns - 1);
    int randomY = distrib(gen);

    std::uniform_int_distribution<size_t> distrib2(0, current_level.Lines - 1);
    int randomX = distrib2(gen);

    std::pair<int, int> new_food{randomX, randomY};
    if (current_level.Matrix[randomX][randomY] == ' ' and
        !Game_Snake.InBody(new_food)) {
      return new_food;
    }
  }
}
