#include "HatchGenerator.h"
#include <iostream>
#include <string>
#include <vector>

bool parseArguments(int argc, char* argv[], double& angle, double& step) {
    angle = 45.0;
    step = 1.0;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--angle" && i + 1 < argc) {
            angle = std::stod(argv[++i]);
        } else if (arg == "--step" && i + 1 < argc) {
            step = std::stod(argv[++i]);
        } else if (arg == "--help") {
            std::cout << "Usage: " << argv[0] << " --angle <degrees> --step <distance>\n";
            return false;
        }
    }

    if (angle < 0 || angle > 180) {
        std::cerr << "Error: Angle must be between 0 and 180 degrees\n";
        return false;
    }

    if (step <= 0) {
        std::cerr << "Error: Step must be positive\n";
        return false;
    }

    return true;
}

int main(int argc, char* argv[]) {
    double angle, step;

    if (!parseArguments(argc, argv, angle, step)) {
        return 1;
    }

    // Create rectangle contour
    std::vector<Point> contour = {
            Point(0.0, 0.0),
            Point(10.0, 0.0),
            Point(10.0, 10.0),
            Point(0.0, 10.0)
    };

    HatchGenerator generator(angle, step);
    auto hatch_lines = generator.generateHatch(contour);

    std::cout << generator.formatOutput(hatch_lines);

    return 0;
}