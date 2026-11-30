#include <Eigen/Dense>
#include <chrono>
#include <cpr/cpr.h>
#include <exception>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <omp.h>
#include <sstream>
#include <stdexcept>
#include <string>

class Task {
public:
  int identifier;
  int size;

  Eigen::MatrixXd a;
  Eigen::VectorXd b;
  Eigen::VectorXd x;

  double time;

  // Constructeur via size
  Task(int size)
      : identifier(0), size(size), a(Eigen::MatrixXd::Random(size, size)),
        b(Eigen::VectorXd::Random(size)), x(Eigen::VectorXd::Zero(size)),
        time(0.0) {
    a = (a.array() + 1.0) / 2.0;
    b = (b.array() + 1.0) / 2.0;
  }

  // Constructeur via JSON
  Task(const std::string &text) {
    auto data = nlohmann::json::parse(text);

    identifier = data.at("identifier").get<int>();
    size = data.at("size").get<int>();
    time = data.at("time").get<double>();

    a.resize(size, size);
    b.resize(size);
    x.resize(size);

    for (int i = 0; i < size; i++) {
      b(i) = data.at("b").at(i).get<double>();
      x(i) = data.at("x").at(i).get<double>();

      for (int j = 0; j < size; j++) {
        a(i, j) = data.at("a").at(i).at(j).get<double>();
      }
    }
  }

  // Résolution du système AX = B
  void work() {
    auto start = std::chrono::steady_clock::now();

    x = a.partialPivLu().solve(b);

    auto end = std::chrono::steady_clock::now();

    time = std::chrono::duration<double>(end - start).count();
  }
  // Sérialisation de la tâche en JSON
  std::string to_json() const {
    nlohmann::json data;

    data["identifier"] = identifier;
    data["size"] = size;
    data["time"] = time;

    data["a"] = nlohmann::json::array();
    data["b"] = nlohmann::json::array();
    data["x"] = nlohmann::json::array();

    for (int i = 0; i < size; i++) {
      nlohmann::json row = nlohmann::json::array();

      for (int j = 0; j < size; j++) {
        row.push_back(a(i, j));
      }

      data["a"].push_back(row);
      data["b"].push_back(b(i));
      data["x"].push_back(x(i));
    }

    return data.dump();
  }
};
void benchmark_threads() {
  const int size = 2500;
  const int repetitions = 5;

  int thread_counts[] = {1, 2, 4, 8, 16, 20};

  Task task(size);

  omp_set_dynamic(0);

  std::cout << "===== OPENMP BENCHMARK =====" << std::endl;
  std::cout << "Matrix size: " << size << std::endl;

  for (int threads : thread_counts) {
    omp_set_num_threads(threads);
    Eigen::setNbThreads(threads);

    // Échauffement
    task.work();

    double total_time = 0.0;

    for (int i = 0; i < repetitions; i++) {
      task.work();
      total_time += task.time;
    }

    double average = total_time / repetitions;

    std::cout << "Threads: " << Eigen::nbThreads()
              << " | Average time: " << average << " seconds"
              << " | Residual error: " << (task.a * task.x - task.b).norm()
              << std::endl;
  }
}
void benchmark_solvers() {
  const int size = 2500;
  const int repetitions = 5;
  const int threads = 8;

  omp_set_dynamic(0);
  omp_set_num_threads(threads);
  Eigen::setNbThreads(threads);

  Task task(size);

  std::string methods[] = {"PartialPivLU", "FullPivLU", "HouseholderQR",
                           "ColPivHouseholderQR"};

  std::cout << "===== EIGEN SOLVERS BENCHMARK =====" << std::endl;
  std::cout << "Matrix size: " << size << std::endl;
  std::cout << "Threads: " << threads << std::endl;
  std::cout << "Repetitions: " << repetitions << std::endl;

  for (const std::string &method : methods) {
    double total_time = 0.0;

    for (int i = -1; i < repetitions; i++) {
      auto start = std::chrono::steady_clock::now();

      if (method == "PartialPivLU") {
        task.x = task.a.partialPivLu().solve(task.b);
      } else if (method == "FullPivLU") {
        task.x = task.a.fullPivLu().solve(task.b);
      } else if (method == "HouseholderQR") {
        task.x = task.a.householderQr().solve(task.b);
      } else if (method == "ColPivHouseholderQR") {
        task.x = task.a.colPivHouseholderQr().solve(task.b);
      }

      auto end = std::chrono::steady_clock::now();

      double elapsed = std::chrono::duration<double>(end - start).count();

      // Ne pas comptabiliser l'échauffement
      if (i >= 0) {
        total_time += elapsed;
      }
    }

    double average = total_time / repetitions;

    double residual = (task.a * task.x - task.b).norm();

    std::cout << method << " | Average time: " << average << " seconds"
              << " | Residual error: " << residual << std::endl;
  }
}
void benchmark_comparison() {
  const int repetitions = 5;
  const int threads = 1;

  omp_set_dynamic(0);
  omp_set_num_threads(threads);
  Eigen::setNbThreads(threads);

  // Charger exactement la même tâche que Python
  std::ifstream file("benchmark_task.json");

  if (!file.is_open()) {
    throw std::runtime_error("Cannot open benchmark_task.json");
  }

  std::stringstream buffer;
  buffer << file.rdbuf();

  Task task(buffer.str());

  std::cout << "===== C++ EIGEN BENCHMARK =====" << std::endl;

  std::cout << "Matrix size: " << task.size << std::endl;
  std::cout << "Threads: " << Eigen::nbThreads() << std::endl;
  std::cout << "Repetitions: " << repetitions << std::endl;

  // Échauffement
  task.work();

  double total_time = 0.0;

  for (int i = 0; i < repetitions; i++) {
    task.work();
    total_time += task.time;
  }

  double average = total_time / repetitions;

  double residual = (task.a * task.x - task.b).norm();

  std::cout << "Average time: " << average << " seconds" << std::endl;

  std::cout << "Residual error: " << residual << std::endl;
}
int main(int argc, char *argv[]) {
  // Mode 1 : Benchmark OpenMP
  if (argc > 1 && std::string(argv[1]) == "--benchmark") {
    benchmark_threads();
    return 0;
  }

  // Mode 2 : Benchmark des solveurs Eigen
  if (argc > 1 && std::string(argv[1]) == "--benchmark-solvers") {
    benchmark_solvers();
    return 0;
  }

  // Mode 3 : Comparaison Python / C++
  if (argc > 1 && std::string(argv[1]) == "--benchmark-comparison") {
    benchmark_comparison();
    return 0;
  }

  // Mode 4 : Minion C++
  const cpr::Url url{"http://127.0.0.1:8000/"};

  std::cout << "Minion C++ started..." << std::endl;

  while (true) {
    try {
      // 1. Récupération d'une tâche via HTTP GET
      std::cout << "Waiting for a task..." << std::endl;

      cpr::Response response = cpr::Get(url);

      if (response.status_code != 200) {
        std::cerr << "GET failed: " << response.status_code << std::endl;

        return 1;
      }

      // 2. Désérialisation JSON
      Task task(response.text);

      std::cout << "Task " << task.identifier
                << " received (size: " << task.size << ")" << std::endl;

      // 3. Exécution de la tâche
      task.work();

      std::cout << "Task " << task.identifier << " completed in " << task.time
                << " seconds" << std::endl;

      // 4. Sérialisation du résultat
      std::string result = task.to_json();

      // 5. Envoi du résultat via HTTP POST
      cpr::Response post_response =
          cpr::Post(url, cpr::Body{result},
                    cpr::Header{{"Content-Type", "application/json"}});

      if (post_response.status_code != 200) {
        std::cerr << "POST failed: " << post_response.status_code << std::endl;

        return 1;
      }

      std::cout << "Result sent: " << post_response.text << std::endl;
    } catch (const std::exception &e) {
      std::cerr << "Error: " << e.what() << std::endl;
      return 1;
    }
  }

  return 0;
}
