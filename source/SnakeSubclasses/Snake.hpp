#ifndef SNAKE
#define SNAKE

#include <deque>
#include <utility>

enum Directions { UP = 0, LEFT, DOWN, RIGHT };

class Snake {
private:
  std::deque<std::pair<int, int>> SnakePos;
  int LifesTotal;
  int LifesLeft;
  int FoodTotal;
  int FoodLeft;

  Directions current_direction = Directions::UP;

public:
  /**
   * @brief Clears the snake's body and places its head at the specified (row,
   * column) spawn coordinate.
   */
  void spawn(std::pair<int, int>);
  /**
   * @brief Moves the snake one step in the given direction if it is not
   * opposite to the current heading.
   * @param newDir Target movement direction.
   * @param eat true if the snake ate a food pellet (grows by 1); false
   * otherwise.
   */
  void move(Directions newDir, bool eat);
  /**
   * @brief Returns the current position of the snake's head.
   * @return Integer pair (row, column) corresponding to SnakePos[0].
   */
  std::pair<int, int> head() {
    if (SnakePos.empty())
      return {0, 0};
    else
      return SnakePos[0];
  }
  /**
   * @brief Initializes both the total and remaining counts for lives and food
   * pellets.
   * @param LL Initial number of lives.
   * @param FL Initial number of food pellets.
   */
  void GetGameInfo(int LL, int FL);
  /**
   * @brief Returns the snake's current movement direction.
   * @return Directions enum value representing current_direction.
   */
  Directions GetCurDir() { return current_direction; }
  /**
   * @brief Returns the number of remaining lives.
   * @return Remaining lives count (LifesLeft).
   */
  int GetLL();
  /**
   * @brief Returns the number of remaining food pellets in the current level.
   * @return Remaining food count (FoodLeft).
   */
  int GetFL();
  /**
   * @brief Returns the initial total number of lives.
   * @return Total lives count (LifesTotal).
   */
  int GetLT();
  /**
   * @brief Returns the total number of food pellets required per level.
   * @return Total food count (FoodTotal).
   */
  int GetFT();
  /**
   * @brief Decrements the remaining food counter (FoodLeft) by one.
   */
  void FoodEaten();
  /**
   * @brief Decrements the remaining lives counter (LifesLeft) by one.
   */
  void LifeLost();
  /**
   * @brief Resets the remaining food counter (FoodLeft) back to FoodTotal.
   */
  void ResetFoods();
  /**
   * @brief Returns the current length of the snake (number of segments).
   * @return Size of the SnakePos deque.
   */
  int getSnakeSize() { return SnakePos.size(); };
  /**
   * @brief Checks whether the given coordinate is occupied by any segment of
   * the snake's body.
   * @param pos Coordinate (row, column) to check.
   * @return true if pos matches any element in SnakePos; false otherwise.
   */
  bool InBody(std::pair<int, int> pos);
};

#endif
