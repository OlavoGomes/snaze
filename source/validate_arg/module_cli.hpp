#ifndef MODULE_CLI_HPP
#define MODULE_CLI_HPP

#include <filesystem>
#include <string>
#include <unordered_map>

struct RunningOptions {
  std::unordered_map<std::string, bool> init_options{{"--fps", false},
                                                     {"--lives", false},
                                                     {"--food", false},
                                                     {"--playertype", false},
                                                     {"levelfile", false}};

  unsigned int fps = 10;
  unsigned int lives = 5;
  unsigned int food = 10;
  std::string playertype = "backtracking";
  std::filesystem::path input_level_file = "./input_level_file.data";
};

/// Returns a Running Options object filled in with the arguments passed via
/// CLI.
RunningOptions parse_cli_arguments(int argc, char **argv);
/*!
 * Prints the error or warning and the usage text and ends the program.
 *
 * \param Erro Error message to be shown (empty for none).
 * \param Warning Warning message to be shown (empty for none).
 */
void usage(std::string Erro = "", std::string Warning = "");

#endif
