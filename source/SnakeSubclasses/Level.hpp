#ifndef LEVEL
#define LEVEL
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

struct Level_map {
  int Lines;
  int Columns;
  std::vector<std::vector<char>> Matrix;
  std::pair<int, int> Spawn;
/**
   * @brief Constructs a Level_map and initializes its Matrix with blank spaces (' ').
   * @param lin Number of rows in the map.
   * @param col Number of columns in the map.
   */
  Level_map(int lin, int col)
      : Lines(lin), Columns(col), Matrix(lin, std::vector<char>(col, ' ')) {};
};

class Level {
  std::vector<Level_map> Levels;

public:
/**
   * @brief Reads, parses, and validates one or more levels from an input text file.
   * @param File_name Path to the input level file.
   * @return true if the file was processed without fatal errors and at least one valid level was loaded; false otherwise.
   */
  bool Input_File(std::filesystem::path File_name);
  /**
   * @brief Returns a copy of the level map at the given index.
   * @param i Index of the requested level.
   * @return Copy of the Level_map structure corresponding to index i.
   */
  Level_map get_level(size_t i) { return Levels[i]; }
  /**
   * @brief Returns the total number of valid levels loaded.
   * @return Number of levels stored in Levels.
   */
  size_t total_levels() { return Levels.size(); }
};

#endif
