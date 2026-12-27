#include "Player.hpp"
#include <random>
#include <algorithm>

Directions Player::next_move(Level_map &CurrentLevel, Snake &snake) {
  if (SolutionMoves.empty()) {
    return random(CurrentLevel, snake);
  }

  // pro backtracking
  Directions next_move = SolutionMoves[0];
  SolutionMoves.pop_front();
  return next_move;
}

Directions Player::random(Level_map &CurrentLevel, Snake &snake) {
  std::vector<Directions> safeMoves;
  // up
  if (snake.GetCurDir() != DOWN) {
    std::pair<int, int> next_move = {snake.head().first - 1,
                                     snake.head().second};
    if (CurrentLevel.Matrix[next_move.first][next_move.second] == ' ' and
        !snake.InBody(next_move)) {
      safeMoves.push_back(UP);
    }
  }
  // down
  if (snake.GetCurDir() != UP) {
    std::pair<int, int> next_move = {snake.head().first + 1,
                                     snake.head().second};

    if (CurrentLevel.Matrix[next_move.first][next_move.second] == ' ' and
        !snake.InBody(next_move)) {
      safeMoves.push_back(DOWN);
    }
  }

  // left

  if (snake.GetCurDir() != RIGHT) {
    std::pair<int, int> next_move = {snake.head().first,
                                     snake.head().second - 1};

    if (CurrentLevel.Matrix[next_move.first][next_move.second] == ' ' and
        !snake.InBody(next_move)) {
      safeMoves.push_back(LEFT);
    }
  }

  // right
  if (snake.GetCurDir() != LEFT) {
    std::pair<int, int> next_move = {snake.head().first,
                                     snake.head().second + 1};

    if (CurrentLevel.Matrix[next_move.first][next_move.second] == ' ' and
        !snake.InBody(next_move)) {
      safeMoves.push_back(RIGHT);
    }
  }

  if (safeMoves.empty()) {
    return snake.GetCurDir();
  }

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<size_t> distrib(0, safeMoves.size() - 1);

  return safeMoves[distrib(gen)];
}


std::vector<Directions> Player::safeMoves(Snake ActualSnake, Level_map& CurrentLevel){
  std::vector<Directions> Safe;
  if (ActualSnake.GetCurDir() != DOWN) {
    std::pair<int, int> next_move = {ActualSnake.head().first - 1,
                                     ActualSnake.head().second};
    if (CurrentLevel.Matrix[next_move.first][next_move.second] != '#' and
        CurrentLevel.Matrix[next_move.first][next_move.second] != '.' and
        !ActualSnake.InBody(next_move) and
        std::find(Visited.begin(),Visited.end(), next_move) == Visited.end() ) {
      Safe.push_back(UP);
    }
  }
  // down
  if (ActualSnake.GetCurDir() != UP) {
    std::pair<int, int> next_move = {ActualSnake.head().first + 1,
                                     ActualSnake.head().second};

    if (CurrentLevel.Matrix[next_move.first][next_move.second] != '#' and
        CurrentLevel.Matrix[next_move.first][next_move.second] != '.' and
        !ActualSnake.InBody(next_move) and 
         std::find(Visited.begin(),Visited.end(), next_move) == Visited.end() ) {
      Safe.push_back(DOWN);
    }
  }

  // left

  if (ActualSnake.GetCurDir() != RIGHT) {
    std::pair<int, int> next_move = {ActualSnake.head().first,
                                     ActualSnake.head().second - 1};

    if (CurrentLevel.Matrix[next_move.first][next_move.second] != '#' and
        CurrentLevel.Matrix[next_move.first][next_move.second] != '.' and
        !ActualSnake.InBody(next_move) and 
         std::find(Visited.begin(),Visited.end(), next_move) == Visited.end() ) {
      Safe.push_back(LEFT);
    }
  }

  // right
  if (ActualSnake.GetCurDir() != LEFT) {
    std::pair<int, int> next_move = {ActualSnake.head().first,
                                     ActualSnake.head().second + 1};

    if (CurrentLevel.Matrix[next_move.first][next_move.second] != '#' and
        CurrentLevel.Matrix[next_move.first][next_move.second] != '.' and
        !ActualSnake.InBody(next_move) and 
         std::find(Visited.begin(),Visited.end(), next_move) == Visited.end() ) {
      Safe.push_back(RIGHT);
    }
  }

  return Safe;
}




bool Player::callSolution(Level_map &CurrentLevel, Snake CurSnake, std::pair<int,int> CurFood) {
  Visited.clear();
  SolutionMoves.clear();
  return find_solution (CurrentLevel,CurSnake,CurFood);
}



bool Player::find_solution(Level_map &CurrentLevel, Snake CurSnake, std::pair<int,int> CurFood) {
  if(CurSnake.head() == CurFood){
    return true;
  }
  Visited.push_back(CurSnake.head());
  auto Safe = safeMoves(CurSnake,CurrentLevel);

  for(int i = 0; i < Safe.size(); i++){
    Snake NextSnake = CurSnake;
    NextSnake.move(Safe[i], false);
    SolutionMoves.push_back(Safe[i]);
    if(find_solution(CurrentLevel, NextSnake, CurFood)) return true;
    SolutionMoves.pop_back();
  }

  return false;
}
