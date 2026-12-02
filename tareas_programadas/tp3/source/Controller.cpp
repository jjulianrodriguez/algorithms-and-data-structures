#include "Controller.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <new>
#include <sstream>
#include <system_error>

#include "MapView.hpp"
#include "Parser.hpp"

const std::string RESULTS_DIR = "resultados";
/**
 * @brief Fuente incluida en assets/ para que los textos se vean igual en cualquier máquina.
 */
const std::string FONT_PATH = "assets/LiberationSans-Regular.ttf";
const std::string NO_ROUTES = "sin rutas";
const double MICROSECONDS = 1e6;

/**
 * @brief Prepara un texto para el CSV: si tiene comas o comillas, lo encierra entre comillas y duplica las internas.
 */
std::string csvField(const std::string& text) {
    if (text.find_first_of(",\"") == std::string::npos) {
        return text;
    }
    std::string quoted = "\"";
    for (char c : text) {
        if (c == '"') {
            quoted += '"';
        }
        quoted += c;
    }
    return quoted + "\"";
}

Controller::Controller(const std::string& city, bool consoleMode)
    : city(city), consoleMode(consoleMode) {}

bool Controller::loadData() {
    const std::string datasets = "data/datasets/" + this->city;
    const std::string tasks = "data/tasks/" + this->city;
    Parser parser;

    if (!parser.initGraph(datasets + "_vertices.csv", datasets + "_edges.csv", this->graph)) {
        return false;
    }
    if (!parser.initUsers(tasks + "_users.csv", this->users)) {
        return false;
    }
    if (!parser.initRequests(tasks + "_requests.csv", this->graph, this->users, this->requests)) {
        return false;
    }

    std::cout << "Ciudad: " << this->city << std::endl;
    std::cout << "Vertices: " << this->graph.getVerticeCount() << std::endl;
    std::cout << "Aristas: " << this->graph.getEdgeCount() << std::endl;
    std::cout << "Usuarios: " << this->users.size() << std::endl;
    std::cout << "Solicitudes: " << this->requests.size() << std::endl;
    return true;
}

std::vector<Controller::Row> Controller::buildRows(const std::vector<const AlgorithmStats*>& stats) const {
    using Cell = std::function<std::string(const AlgorithmStats&)>;
    std::vector<Row> rows;

    const auto add = [&rows, &stats](const std::string& label, const Cell& cell) {
        std::vector<std::string> values;
        for (const AlgorithmStats* st : stats) {
            values.push_back(cell(*st));
        }
        rows.emplace_back(label, values);
    };
    const auto addRoute = [&add](const std::string& label, const Cell& cell) {
        add(label, [&cell](const AlgorithmStats& st) {
            return !st.minRoute.found ? NO_ROUTES : cell(st);
        });
    };

    addRoute("TEV minimo (s)", [](const AlgorithmStats& st) { 
        return formatNumber(st.minRoute.tev, 4); 
    });
    addRoute("TTV de la ruta de TEV minimo (s)", [](const AlgorithmStats& st) { 
        return formatNumber(st.minRoute.ttv, 4); 
    });
    addRoute("umin -> vmin", [](const AlgorithmStats& st) {
        return std::to_string(st.minRoute.path.front()) + " -> " + std::to_string(st.minRoute.path.back());
    });
    addRoute("DT(umin, vmin) (m)", [](const AlgorithmStats& st) { 
        return formatNumber(st.minRoute.distance, 2); 
    });

    addRoute("TEV maximo (s)", [](const AlgorithmStats& st) { 
        return formatNumber(st.maxRoute.tev, 4); 
    });
    addRoute("TTV de la ruta de TEV maximo (s)", [](const AlgorithmStats& st) { 
        return formatNumber(st.maxRoute.ttv, 4); 
    });
    addRoute("umax -> vmax", [](const AlgorithmStats& st) {
        return std::to_string(st.maxRoute.path.front()) + " -> " + std::to_string(st.maxRoute.path.back());
    });
    addRoute("DT(umax, vmax) (m)", [](const AlgorithmStats& st) { 
        return formatNumber(st.maxRoute.distance, 2); 
    });

    addRoute("TEV promedio (s)", [](const AlgorithmStats& st) { 
        return formatNumber(st.avgTev, 4); 
    });
    addRoute("TTV promedio (s)", [](const AlgorithmStats& st) { 
        return formatNumber(st.avgTtv, 4); 
    });
    addRoute("Mayor diferencia TEV - TTV (s)", [](const AlgorithmStats& st) { 
        return formatNumber(st.maxDifference, 4); 
    });
    addRoute("Menor cantidad de aristas", [](const AlgorithmStats& st) { 
        return std::to_string(st.minEdges); 
    });
    addRoute("Mayor cantidad de aristas", [](const AlgorithmStats& st) { 
        return std::to_string(st.maxEdges); 
    });

    add("Tiempo minimo por ruta (us)", [](const AlgorithmStats& st) { 
        return formatNumber(st.minRouteTime * MICROSECONDS, 3); 
    });
    add("Tiempo maximo por ruta (us)", [](const AlgorithmStats& st) { 
        return formatNumber(st.maxRouteTime * MICROSECONDS, 3); 
    });
    add("Tiempo promedio por ruta (us)", [](const AlgorithmStats& st) { 
        return formatNumber(st.avgRouteTime * MICROSECONDS, 3); 
    });
    add("Reutilizaciones", [](const AlgorithmStats& st) { 
        return std::to_string(st.reuseCount); 
    });
    add("Tiempo de precalculo (s)", [](const AlgorithmStats& st) { 
        return formatNumber(st.prepareTime, 4); 
    });
    for (int p = 0; p < 3; ++p) {
        add("Tiempo prioridad " + std::to_string(p + 1) + " (s)", [p](const AlgorithmStats& st) { 
            return formatNumber(st.timeByPriority[p], 4); 
        });
    }
    add("Tiempo total (s)", [](const AlgorithmStats& st) { 
        return formatNumber(st.totalTime, 4); 
    });
    return rows;
}

void Controller::printTable(const std::vector<const AlgorithmStats*>& stats) const {
    const std::vector<Row> rows = this->buildRows(stats);
    const std::string header = "Estadistica";

    size_t labelWidth = header.size();
    size_t valueWidth = 0;
    for (const AlgorithmStats* st : stats) {
        valueWidth = std::max(valueWidth, st->name.size());
    }
    for (const Row& row : rows) {
        labelWidth = std::max(labelWidth, row.first.size());
        for (const std::string& value : row.second) {
            valueWidth = std::max(valueWidth, value.size());
        }
    }
    const size_t totalWidth = labelWidth + stats.size() * (valueWidth + 3);

    std::cout << "\n" << std::left << std::setw(static_cast<int>(labelWidth)) << header;
    for (const AlgorithmStats* st : stats) {
        std::cout << " | " << std::right << std::setw(static_cast<int>(valueWidth)) << st->name;
    }
    std::cout << "\n" << std::string(totalWidth, '-') << std::endl;

    for (const Row& row : rows) {
        std::cout << std::left << std::setw(static_cast<int>(labelWidth)) << row.first;
        for (const std::string& value : row.second) {
            std::cout << " | " << std::right << std::setw(static_cast<int>(valueWidth)) << value;
        }
        std::cout << std::endl;
    }
    std::cout << std::left;
}

bool Controller::exportCycle(const Simulation& simulation, std::string& fileName) const {
    std::error_code error;
    std::filesystem::create_directories(RESULTS_DIR, error);
    if (error) {
        return false;
    }

    fileName = RESULTS_DIR + "/" + this->city + "_ciclo" + std::to_string(simulation.getCycle()) + ".csv";
    std::ofstream file(fileName);
    if (!file) {
        return false;
    }

    file << "ciudad," << csvField(this->city) << "\n";
    file << "ciclo," << simulation.getCycle() << "\n";
    file << "\n";

    std::vector<const AlgorithmStats*> stats;
    for (const AlgorithmStats& st : simulation.getStats()) {
        stats.push_back(&st);
    }

    file << "estadistica";
    for (const AlgorithmStats* st : stats) {
        file << "," << csvField(st->name);
    }
    file << "\n";
    for (const Row& row : this->buildRows(stats)) {
        file << csvField(row.first);
        for (const std::string& value : row.second) {
            file << "," << csvField(value);
        }
        file << "\n";
    }
    return static_cast<bool>(file);
}

int Controller::readOption(int min, int max) const {
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream stream(line);
        int option = 0;
        char extra = 0;
        if (stream >> option && !(stream >> extra) && option >= min && option <= max) {
            return option;
        }
        std::cout << "Opcion invalida. Digite un numero entre " << min << " y " << max << ": ";
    }
    return -1;
}

void Controller::showMainMenu() const {
    std::cout << "\n========== Menu principal ==========" << std::endl;
    std::cout << "1. Iniciar un ciclo de simulacion" << std::endl;
    std::cout << "2. Ver los resultados del ultimo ciclo" << std::endl;
    std::cout << "3. Salir" << std::endl;
    std::cout << "Opcion: ";
}

void Controller::showResults(const Simulation& simulation) const {
    const std::vector<AlgorithmStats>& allStats = simulation.getStats();
    const int all = static_cast<int>(allStats.size()) + 1;
    const int back = all + 1;

    while (true) {
        std::cout << "\n===== Resultados del ciclo " << simulation.getCycle() << " =====" << std::endl;
        for (size_t i = 0; i < allStats.size(); ++i) {
            std::cout << i + 1 << ". " << allStats[i].name << std::endl;
        }
        std::cout << all << ". Los tres algoritmos" << std::endl;
        std::cout << back << ". Volver al menu principal" << std::endl;
        std::cout << "Opcion: ";

        const int option = this->readOption(1, back);
        if (option == -1 || option == back) {
            return;
        }

        std::vector<const AlgorithmStats*> selected;
        if (option == all) {
            for (const AlgorithmStats& stats : allStats) {
                selected.push_back(&stats);
            }
        } else {
            selected.push_back(&allStats[option - 1]);
        }
        this->printTable(selected);
    }
}

void Controller::runCycle(Simulation& simulation) const {
    std::cout << "\nCalculando el ciclo " << simulation.getCycle() + 1 << "..." << std::endl;
              
    simulation.runCycle();
    std::cout << "Ciclo " << simulation.getCycle() << " terminado." << std::endl;

    std::string fileName;
    if (this->exportCycle(simulation, fileName)) {
        std::cout << "Resultados guardados en " << fileName << std::endl;
    } else {
        std::cerr << "No se pudieron guardar los resultados en " << RESULTS_DIR << "/" << std::endl;
    }
}

void Controller::runConsole(Simulation& simulation) const {
    bool running = true;
    while (running) {
        this->showMainMenu();
        const int option = this->readOption(1, 3);

        if (option == 1) {
            this->runCycle(simulation);
            this->showResults(simulation);
        } else if (option == 2) {
            if (simulation.getCycle() == 0) {
                std::cout << "Todavia no se ha ejecutado ningun ciclo." << std::endl;
            } else {
                this->showResults(simulation);
            }
        } else {
            running = false;
        }
    }
}

int Controller::runGui(Simulation& simulation) const {
    MapView view(this->graph, this->city);
    if (!view.loadFont(FONT_PATH)) {
        std::cerr << "No se pudo cargar la fuente " << FONT_PATH << std::endl;
        return 1;
    }

    while (view.isOpen()) {
        const MapView::Action action = view.processEvents();
        if (action == MapView::Action::Quit) {
            view.close();
        } else if (action == MapView::Action::NewCycle) {
            view.showBusy("Calculando Ciclo " + std::to_string(simulation.getCycle() + 1));
            this->runCycle(simulation);

            std::vector<const AlgorithmStats*> selected;
            for (const AlgorithmStats& stats : simulation.getStats()) {
                selected.push_back(&stats);
            }
            this->printTable(selected);

            view.setResults(simulation.getStats(), simulation.getCycle());
            view.discardEvents();
        } else {
            view.render();
        }
    }
    return 0;
}

int Controller::run() {
    if (!this->loadData()) {
        std::cerr << "No se pudieron cargar los datos de " << this->city << std::endl;
        return 1;
    }

    int status = 0;
    try {
        Simulation simulation(this->graph, this->users, this->requests);
        if (this->consoleMode) {
            this->runConsole(simulation);
        } else {
            status = this->runGui(simulation);
        }
    } catch (const std::bad_alloc&) {
        std::cerr << "No hay memoria suficiente para Floyd-Warshall" << std::endl;
        return 1;
    }

    std::cout << "\nSaliendo del programa." << std::endl;
    return status;
}
