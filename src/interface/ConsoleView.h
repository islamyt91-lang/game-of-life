#ifndef CONSOLEVIEW_H
#define CONSOLEVIEW_H

#include <memory>
#include <string>
#include "View.h"
#include "GridWriter.h"


class ConsoleView : public View {
public:
    ConsoleView(std::unique_ptr<GridWriter> writer, std::string outputDir);

    void run(Game& game) override;

private:
    std::unique_ptr<GridWriter> writer;
    std::string outputDir;

    std::string fileFor(int iteration) const;
};

#endif 
