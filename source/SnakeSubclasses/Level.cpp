#include "Level.hpp"

bool Level::Input_File(std::filesystem::path File_name) {
  std::ifstream file(File_name);
  if (!file.is_open()) {
    std::cerr << "Erro ao abrir o arquivo\n";
    return false;
  }

  int lin, col;

  while (file >> lin >> col) {
    if (lin <= 0 or col <= 0 or lin > 100 or col > 100) {
      std::cerr << "Erro ao carregar numero de linhas e colunas";
      return false;
    }
    std::string lixo;
    std::getline(file, lixo);

    Level_map temp(lin, col);
    size_t find_spaw = 0;

    for (int i = 0; i < lin; i++) {
      std::string linha;
      std::getline(file, linha);
      for (int k = 0; k < col; k++) {
        if (linha[k] == '&') {
          temp.Spawn = {i, k};
          find_spaw++;
        }
        temp.Matrix[i][k] = linha[k];
      }
    }
    if (find_spaw > 1 or find_spaw <= 0) {
      continue;
    } else {
      Levels.push_back(temp);
    }
  }
  if (Levels.empty()) {
    return false;
  }
  return true;
}
