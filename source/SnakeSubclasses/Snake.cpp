#include "Snake.hpp"
#include "iostream"

bool Snake::InBody(std::pair<int,int> pos ){
  for(int i = 0;i < SnakePos.size();i++){
    if(SnakePos[i] == pos) return true;
  }
  return false;
}

void Snake::ResetFoods(){
  FoodLeft = FoodTotal;
}

void Snake::GetGameInfo(int LL, int FL) {
  LifesLeft = LL; LifesTotal = LL;
  FoodLeft = FL; FoodTotal = FL;
}

int Snake::GetLL() { return LifesLeft; }
int Snake::GetFL() { return FoodLeft; }
int Snake::GetFT() { return FoodTotal;}
int Snake::GetLT() { return LifesTotal;}

void Snake::FoodEaten() {FoodLeft--;}
void Snake::LifeLost() {LifesLeft--;}

void Snake::spawn(std::pair<int, int> spawn) {
  SnakePos.clear();
  SnakePos.push_front(spawn);
}

void Snake::move(Directions newDir, bool eat) { 
  if (newDir == UP and current_direction != DOWN) {
    SnakePos.push_front({head().first - 1, head().second});
    current_direction = newDir;

    if (!eat) {
      SnakePos.pop_back();
    }

  } else if (newDir == LEFT and current_direction != RIGHT) {
    SnakePos.push_front({head().first, head().second - 1});
    current_direction = newDir;

    if (!eat) {
      SnakePos.pop_back();
    }

  } else if (newDir == RIGHT and current_direction != LEFT) {
    SnakePos.push_front({head().first, head().second + 1});
    current_direction = newDir;

    if (!eat) {
      SnakePos.pop_back();
    }

  } else if (newDir == DOWN and current_direction != UP) {
    SnakePos.push_front({head().first + 1, head().second});
    current_direction = newDir;

    if (!eat) {
      SnakePos.pop_back();
    }
  } else {
    std::cerr << "Invalid movement";
  }
}
