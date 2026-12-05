#include "ParallelUpdater.h"
#include <algorithm>
#include <thread>
#include <vector>

ParallelUpdater::ParallelUpdater(unsigned n) : nbThreads(n) {
    if (nbThreads == 0) {
        nbThreads = std::max(1u, std::thread::hardware_concurrency());
    }
}

unsigned ParallelUpdater::getNbThreads() const {
    return nbThreads;
}

bool ParallelUpdater::update(Grid& grid, const Rule& rule) {
    const int rows = grid.getRows();
<<<<<<< HEAD
    const int cols = grid.getCols();
    const int nb = static_cast<int>(std::min<unsigned>(nbThreads, static_cast<unsigned>(rows)));
    const int band = (rows + nb - 1) / nb;   // nombre de lignes par thread

    // Lance 'task(firstRow, lastRow, threadIndex)' sur chaque bande et attend la fin.
    auto runInParallel = [&](auto task) {
        std::vector<std::thread> threads;
        threads.reserve(static_cast<std::size_t>(nb));
        for (int t = 0; t < nb; ++t) {
            const int first = t * band;
            const int last = std::min(rows, first + band);
            if (first >= last) break;
            threads.emplace_back(task, first, last, t);
        }
        for (std::thread& th : threads) th.join();
    };

    // 1) Calcul : chaque thread lit toute la grille mais n'écrit que le 'nextState' de sa bande.
    runInParallel([&](int first, int last, int) {
        for (int r = first; r < last; ++r) {
            for (int c = 0; c < cols; ++c) {
                Cell& cell = grid.getCell(r, c);
                cell.setNextState(rule.computeNextState(cell.getState(),
                                                        grid.countAliveNeighbours(r, c)));
            }
        }
    });
    // join() garantit que tous les calculs sont finis avant l'application.

    // 2) Application : chaque thread note s'il a vu un changement dans sa bande.
    std::vector<char> changedByThread(static_cast<std::size_t>(nb), 0);
    runInParallel([&](int first, int last, int t) {
        for (int r = first; r < last; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid.getCell(r, c).applyNextState()) {
                    changedByThread[static_cast<std::size_t>(t)] = 1;
                }
            }
        }
    });

    return std::any_of(changedByThread.begin(), changedByThread.end(),
                       [](char v) { return v != 0; });
=======
    const int nb = static_cast<int>(std::min<unsigned>(nbThreads, static_cast<unsigned>(rows)));
    const int band = (rows + nb - 1) / nb;               

    std::vector<std::thread> threads;
    threads.reserve(nb);
    for (int t = 0; t < nb; ++t) {
        const int first = t * band;
        const int last = std::min(rows, first + band);
        threads.emplace_back([&grid, &rule, first, last] {
            computeRows(grid, rule, first, last);
        });
    }
    for (std::thread& th : threads) th.join();          

    
    std::vector<char> changed(static_cast<std::size_t>(nb), 0);   
    threads.clear();
    for (int t = 0; t < nb; ++t) {
        const int first = t * band;
        const int last = std::min(rows, first + band);
        threads.emplace_back([&grid, &changed, t, first, last] {
            changed[static_cast<std::size_t>(t)] = applyRows(grid, first, last) ? 1 : 0;
        });
    }
    for (std::thread& th : threads) th.join();

    return std::any_of(changed.begin(), changed.end(), [](char c) { return c != 0; });
>>>>>>> 0d0de55 (Projet complet : interface console + SFML, service aligne, tests, exemples)
}
