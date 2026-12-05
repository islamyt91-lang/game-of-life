#include "Application.h"
#include "FileGridReader.h"
#include "FileGridWriter.h"
#include "ConwayRule.h"
#include "SequentialUpdater.h"
#include "ParallelUpdater.h"
#include "ToroidalTopology.h"
#include "GameTester.h"
#include "ConsoleView.h"
#include "SfmlView.h"
#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace {
int toPositiveInt(const std::string& text, const std::string& option) {
    try {
        std::size_t pos = 0;
        const int value = std::stoi(text, &pos);
        if (pos != text.size() || value < 0) throw std::invalid_argument("");
        return value;
    } catch (const std::exception&) {
        throw std::invalid_argument("valeur invalide pour " + option + " : " + text);
    }
}
} 

Application::Application(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        args.emplace_back(argv[i]);
    }
}

void Application::printUsage() {
    std::cout <<
        "Usage : jeu_de_la_vie <fichier> [options]\n"
        "        jeu_de_la_vie --test\n\n"
        "Options :\n"
        "  -c, --console        mode console (ecrit les iterations dans <fichier>_out/)\n"
        "  -g, --graphique      mode graphique SFML (par defaut)\n"
        "  -n, --iterations N   nombre maximal d'iterations\n"
        "  -d, --delai MS       delai entre deux iterations en mode graphique\n"
        "  -t, --torique        grille torique\n"
        "  -p, --parallele      calcul parallele\n"
        "      --test           lance les tests unitaires\n"
        "  -h, --help           affiche cette aide\n";
}

void Application::parseArgs() {
    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string& a = args[i];
        auto nextValue = [&]() -> const std::string& {
            if (i + 1 >= args.size()) throw std::invalid_argument("valeur manquante apres " + a);
            return args[++i];
        };

        if (a == "-c" || a == "--console")              config.mode = Mode::CONSOLE;
        else if (a == "-g" || a == "--graphique")       config.mode = Mode::GRAPHIC;
        else if (a == "--test")                         config.mode = Mode::TEST;
        else if (a == "-t" || a == "--torique")         config.toroidal = true;
        else if (a == "-p" || a == "--parallele")       config.parallel = true;
        else if (a == "-n" || a == "--iterations")      config.maxIterations = toPositiveInt(nextValue(), a);
        else if (a == "-d" || a == "--delai")           config.delayMs = toPositiveInt(nextValue(), a);
        else if (!a.empty() && a[0] == '-')             throw std::invalid_argument("option inconnue : " + a);
        else if (config.inputPath.empty())              config.inputPath = a;
        else throw std::invalid_argument("un seul fichier d'entree est attendu");
    }

    if (config.mode != Mode::TEST && config.inputPath.empty()) {
        throw std::invalid_argument("fichier d'entree manquant");
    }
    if (config.maxIterations < 0) {
        config.maxIterations = (config.mode == Mode::CONSOLE) ? 100 : 100000;
    }
}

Game Application::buildGame() const {
    std::unique_ptr<Topology> topology;
    if (config.toroidal) topology = std::make_unique<ToroidalTopology>();

    FileGridReader reader;
    Grid grid = reader.read(config.inputPath, std::move(topology));

    std::unique_ptr<GridUpdater> updater;
    if (config.parallel) updater = std::make_unique<ParallelUpdater>();
    else                 updater = std::make_unique<SequentialUpdater>();

    return Game(std::move(grid), std::make_unique<ConwayRule>(), std::move(updater),
                config.maxIterations);
}

std::string Application::outputDirFor(const std::string& inputPath) const {
    const std::filesystem::path input(inputPath);
    return (input.parent_path() / (input.stem().string() + "_out")).string();
}

std::unique_ptr<View> Application::buildView() const {
    if (config.mode == Mode::CONSOLE) {
        return std::make_unique<ConsoleView>(std::make_unique<FileGridWriter>(),
                                             outputDirFor(config.inputPath));
    }
    return std::make_unique<SfmlView>(config.cellSize, config.delayMs);
}

int Application::run() {
    try {
        for (const std::string& a : args) {
            if (a == "-h" || a == "--help") { printUsage(); return 0; }
        }
        parseArgs();

        if (config.mode == Mode::TEST) {
            GameTester tester;
            return tester.runAll() ? 0 : 1;
        }

        Game game = buildGame();
        std::unique_ptr<View> view = buildView();
        view->run(game);
        return 0;
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Erreur : " << e.what() << "\n\n";
        printUsage();
        return 1;
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }
}
