#include "Parser.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <unordered_set>

std::vector<std::string> Parser::split(const std::string& line) {
  std::vector<std::string> fields;
  std::stringstream stream(line);
  std::string field;
  while (std::getline(stream, field, ',')) {
    fields.push_back(field);
  }
  return fields;
}

bool Parser::readCsv(const std::string& path, std::vector<std::vector<std::string>>& rows) {
  std::ifstream file(path);
  if (!file.is_open()) {
    std::cerr << "Error: no se pudo abrir " << path << std::endl;
    return false;
  }

  std::string line;
  std::getline(file, line);

  while (std::getline(file, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (line.empty()) {
      continue;
    }
    rows.push_back(this->split(line));
  }

  file.close();
  return true;
}

void Parser::warn(const std::string& path, const std::vector<std::string>& row,
    const std::string& reason) {
  std::string line;
  for (size_t i = 0; i < row.size(); ++i) {
    if (i > 0) {
      line += ",";
    }
    line += row[i];
  }
  std::cerr << "Aviso: " << path << ": se descarta la fila '" << line << "' (" << reason << ")" << std::endl;
}

bool Parser::loadVertices(const std::string& path, Graph& graph) {
  std::vector<std::vector<std::string>> rows;
  if (!this->readCsv(path, rows)) {
    return false;
  }

  for (const std::vector<std::string>& row : rows) {
    if (row.size() < 3) {
      this->warn(path, row, "faltan columnas");
      continue;
    }
    try {
      int id = std::stoi(row[0]);
      double latitude = std::stod(row[1]);
      double longitude = std::stod(row[2]);
      if (!graph.addVertice(id, "", latitude, longitude)) {
        this->warn(path, row, "id de vertice repetido");
      }
    } catch (const std::exception&) {
      this->warn(path, row, "valor no numerico");
    }
  }
  return true;
}

bool Parser::loadEdges(const std::string& path, Graph& graph) {
  std::vector<std::vector<std::string>> rows;
  if (!this->readCsv(path, rows)) {
    return false;
  }

  for (const std::vector<std::string>& row : rows) {
    if (row.size() < 5) {
      this->warn(path, row, "faltan columnas");
      continue;
    }
    try {
      int origin = std::stoi(row[0]);
      int destination = std::stoi(row[1]);
      double distance = std::stod(row[2]);
      double speed = std::stod(row[3]);
      bool bidirectional = std::stoi(row[4]) == 1;
      if (!graph.addEdge(origin, destination, distance, speed, bidirectional)) {
        this->warn(path, row, "vertice inexistente, lazo o distancia/velocidad <= 0");
      }
    } catch (const std::exception&) {
      this->warn(path, row, "valor no numerico");
    }
  }
  return true;
}

bool Parser::initGraph(const std::string& verticesPath, const std::string& edgesPath, Graph& graph) {
  if (!this->loadVertices(verticesPath, graph)) {
    return false;
  }
  return this->loadEdges(edgesPath, graph);
}

bool Parser::initUsers(const std::string& path, std::vector<User>& users) {
  std::vector<std::vector<std::string>> rows;
  if (!this->readCsv(path, rows)) {
    return false;
  }

  std::unordered_set<int> seen;
  for (const std::vector<std::string>& row : rows) {
    if (row.size() < 3) {
      this->warn(path, row, "faltan columnas");
      continue;
    }
    try {
      int id = std::stoi(row[0]);
      int filePriority = std::stoi(row[1]);
      if (filePriority < 1 || filePriority > 3) {
        this->warn(path, row, "prioridad fuera de 1..3");
        continue;
      }
      if (!seen.insert(id).second) {
        this->warn(path, row, "id de usuario repetido");
        continue;
      }
      users.push_back(User(id, row[2], filePriority - 1));
    } catch (const std::exception&) {
      this->warn(path, row, "valor no numerico");
    }
  }
  return true;
}

bool Parser::initRequests(const std::string& path, const Graph& graph,
                          const std::vector<User>& users, std::vector<Request>& requests) {
  std::vector<std::vector<std::string>> rows;
  if (!this->readCsv(path, rows)) {
    return false;
  }

  std::unordered_set<int> userIds;
  for (const User& user : users) {
    userIds.insert(user.getId());
  }

  int nextId = 1;
  for (const std::vector<std::string>& row : rows) {
    if (row.size() < 3) {
      this->warn(path, row, "faltan columnas");
      continue;
    }
    try {
      int userId = std::stoi(row[0]);
      int origin = std::stoi(row[1]);
      int target = std::stoi(row[2]);

      if (userIds.find(userId) == userIds.end()) {
        this->warn(path, row, "usuario inexistente");
        continue;
      }
      if (!graph.hasVertice(origin) || !graph.hasVertice(target)) {
        this->warn(path, row, "vertice de origen o destino inexistente");
        continue;
      }
      requests.push_back(Request(nextId, userId, origin, target));
      ++nextId;
    } catch (const std::exception&) {
      this->warn(path, row, "valor no numerico");
    }
  }
  return true;
}
