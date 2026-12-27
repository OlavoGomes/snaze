#ifndef MODULE_CLI_CPP
#define MODULE_CLI_CPP

#include "module_cli.hpp"
#include <cstdlib>
#include <filesystem>
#include <iomanip>
#include <iostream>

void usage(std::string Erro, std::string Warning) {
  if (Erro != "") {
    std::cerr << "\n" << "ERRO: " << std::quoted(Erro) << "\n\n";
  }

  if (Warning != "") {
    std::cerr << "\n" << "WARNING: " << std::quoted(Warning) << "\n\n";
  }

  std::cout
      << "Usage: snaze [<options>] <input_level_file>\n"
      << "Game simulation options:\n"
      << "--help               Print this help text.\n"
      << "--fps <num>          Number of frames (board) presented per second.\n"
      << "--lives <num>        Number of lives the snake shall have. Default = "
         "5.\n"
      << "--food <num>         Number of food pellets for the entire "
         "simulation. Default = 10.\n"
      << "--playertype <type>  Type of snake intelligence: random, "
         "backtracking. Default = backtracking\n";

  std::exit(Erro.empty() ? EXIT_SUCCESS : EXIT_FAILURE);
}

/// Returns a Running Options object filled in with the arguments passed via
/// CLI.
RunningOptions parse_cli_arguments(int argc, char **argv) {
  RunningOptions run_opt;
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      auto c = argv[i][1];
      if (c != '-') {
        usage("Invalid command line argument");
      }

      if (std::string(argv[i]) == "--help") {
        usage();
      }

      else if (std::string(argv[i]) == "--fps") {
        if (i + 1 >= argc) {
          usage("Missing fps number");
        }
        ++i;
        try {
          std::size_t pos = 0;
          int fpsNumber = std::stoi(argv[i], &pos);
          if (pos != std::string(argv[i]).size() or fpsNumber <= 0) {
            usage("Invalid fps number");
          }
          run_opt.fps = static_cast<unsigned int>(fpsNumber);
        } catch (const std::exception &erro) {
          usage("Invalid fps number");
        }
        run_opt.init_options.at("--fps") = true;
      }

      else if (std::string(argv[i]) == "--lives") {
        if (i + 1 >= argc) {
          usage("Missing lives Number");
        }
        i++;
        try {
          std::size_t pos = 0;
          int livesNumber = std::stoi(argv[i], &pos);
          if (pos != std::string(argv[i]).size() or livesNumber <= 0) {
            usage("Invalid lives number");
          }
          run_opt.lives = static_cast<unsigned int>(livesNumber);
        } catch (const std::exception &erro) {
          usage("Invalid lives number");
        }
        run_opt.init_options.at("--lives") = true;
      }

      else if (std::string(argv[i]) == "--food") {
        if (i + 1 >= argc) {
          usage("Missing food Number");
        }
        i++;
        try {
          std::size_t pos = 0;
          int foodNumber = std::stoi(argv[i], &pos);
          if (pos != std::string(argv[i]).size() or foodNumber <= 0) {
            usage("Invalid food number");
          }
          run_opt.food = static_cast<unsigned int>(foodNumber);
        } catch (const std::exception &erro) {
          usage("Invalid food number");
        }
        run_opt.init_options.at("--food") = true;
      }

      else if (std::string(argv[i]) == "--playertype") {
        if (i + 1 >= argc) {
          usage("Missing the playertype");
        }
        ++i;
        if (std::string(argv[i]) == "random") {
          run_opt.playertype = "random";
        } else if (std::string(argv[i]) == "backtracking") {
          run_opt.playertype = "backtracking";
        } else {
          usage("Invalid player type");
        }
        run_opt.init_options.at("--playertype") = true;
      } else {
        usage("Invalid command line argument");
      }
    } else {
      std::filesystem::path levelFile = argv[i];
      if (!std::filesystem::exists(levelFile)) {
        usage("Level file not found");
      }
      run_opt.init_options.at("levelfile") = true;
      run_opt.input_level_file = levelFile;
    }
  }
  if (!run_opt.init_options.at("levelfile")) {
    usage("Missing level file");
  }
  return run_opt;
}

#endif
