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
    const int nb = static_cast<int>(std::min<unsigned>(nbThreads, static_cast<unsigned>(rows)));
    const int band = (rows + nb - 1) / nb;               // lignes par thread (arrondi au-dessus)

    // Phase 1 : calcul des prochains états, en parallèle
    std::vector<std::thread> threads;
    threads.reserve(nb);
    for (int t = 0; t < nb; ++t) {
        const int first = t * band;
        const int last = std::min(rows, first + band);
        threads.emplace_back([&grid, &rule, first, last] {
            computeRows(grid, rule, first, last);
        });
    }
    for (std::thread& th : threads) th.join();          // on attend que TOUT soit calculé

    // Phase 2 : application, en parallèle
    std::vector<char> changed(static_cast<std::size_t>(nb), 0);   // un résultat par thread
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
}
