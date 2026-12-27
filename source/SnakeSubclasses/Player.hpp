#ifndef PLAYER
#define PLAYER

#include "Level.hpp"
#include "Snake.hpp"
class Player {
private:
  std::deque<Directions> SolutionMoves;
  std::vector<std::pair<int,int>> Visited; // for backtracking
public:
/**
   * @brief Recursively searches for a path from the snake's head to the food pellet using backtracking.
   * @param CurrentLevel Reference to the current level map.
   * @param CurSnake Simulated snake state at the current recursion step.
   * @param CurFood Coordinates (row, column) of the target food pellet.
   * @return true if a valid sequence of moves to CurFood was found; false otherwise.
   */
  bool find_solution(Level_map &CurrentLevel, Snake CurSnake, std::pair<int,int> CurFood);

/**
   * @brief Selects a random safe direction for the snake.
   * @param CurrentLevel Reference to the current level map.
   * @param snake Reference to the current snake.
   * @return Randomly chosen safe direction, or the snake's current direction if trapped.
   */
  Directions random(Level_map &CurrentLevel, Snake &snake);
/**
   * @brief Provides the next movement direction for the snake.
   * @param CurrentLevel Reference to the current level map.
   * @param snake Reference to the current snake.
   * @return Next direction for the snake to follow.
   */
  Directions next_move(Level_map &CurrentLevel, Snake &snake);
  /**
   * @brief Checks whether the solution move queue is empty.
   * @return true if SolutionMoves has no stored moves; false otherwise.
   */
  bool EmptySolution(){return SolutionMoves.empty();}
/**
   * @brief Clears Visited and SolutionMoves, then initiates the backtracking search via find_solution().
   * @param CurrentLevel Reference to the current level map.
   * @param CurSnake Copy of the current snake state.
   * @param CurFood Coordinates (row, column) of the target food pellet.
   * @return true if a path to the food was found; false otherwise.
   */
  bool callSolution(Level_map &CurrentLevel, Snake CurSnake, std::pair<int,int> CurFood);
/**
   * @brief Finds all valid, unvisited, and collision-free candidate directions for backtracking.
   * @param ActualSnake Copy of the snake state at the current search step.
   * @param CurrentLevel Reference to the current level map.
   * @return Vector containing all safe candidate directions to explore.
   */
  std::vector<Directions> safeMoves(Snake ActualSnake, Level_map& CurrentLevel);
};

#endif
