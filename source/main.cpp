#include <iostream>
#include <string_view>

int runConsole();
#ifdef TOURNAMENT_WITH_QT
int runGui(int argc, char* argv[]);
#endif

int main(int argc, char* argv[]) {
    const std::string_view mode = argc > 1 ? argv[1] : "--cli";
    if (mode == "--cli") {
        return runConsole();
    }
    if (mode == "--gui") {
#ifdef TOURNAMENT_WITH_QT
        // Keep argv[0] and remove our mode flag before Qt reads its own options.
        argv[1] = argv[0];
        return runGui(argc - 1, argv + 1);
#else
        std::cerr << "GUI is not built. Configure CMake with -DTOURNAMENT_WITH_QT=ON.\n";
        return 2;
#endif
    }
    std::ostream& out = mode == "--help" ? std::cout : std::cerr;
    out << "Usage: tournament [--cli | --gui | --help]\n";
    return mode == "--help" ? 0 : 2;
}
