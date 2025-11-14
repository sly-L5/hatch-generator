#pragma once

#include <vector>
#include <cmath>
#include <numbers>
#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

struct Point {
    double x;
    double y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}
};

struct Line {
    Point start;
    Point end;
    Line(Point start = Point(), Point end = Point()) : start(start), end(end) {}
};

class HatchGenerator {
private:
    double angle_degrees_;
    double step_;

public:
    HatchGenerator(double angle_deg, double step) : angle_degrees_(angle_deg), step_(step) {}

    std::vector<Line> generateHatch(const std::vector<Point>& contour) {
        std::vector<Line> hatch_lines;

        if (contour.empty() || step_ <= 0) {
            return hatch_lines;
        }

        // Find bounding box
        double x_min = contour[0].x, x_max = contour[0].x;
        double y_min = contour[0].y, y_max = contour[0].y;

        for (const auto& point : contour) {
            x_min = std::min(x_min, point.x);
            x_max = std::max(x_max, point.x);
            y_min = std::min(y_min, point.y);
            y_max = std::max(y_max, point.y);
        }

        double angle_rad = angle_degrees_ * std::numbers::pi / 180.0;
        double cos_angle = std::cos(angle_rad);
        double sin_angle = std::sin(angle_rad);

        // Calculate diagonal for number of lines
        double diagonal = std::sqrt(std::pow(x_max - x_min, 2) + std::pow(y_max - y_min, 2));
        int num_lines = static_cast<int>(diagonal / step_) + 2;

        for (int i = 0; i <= num_lines; ++i) {
            double t = -diagonal/2 + i * step_;
            std::vector<Point> intersections;

            // Left edge (x = x_min)
            if (std::abs(cos_angle) > 1e-10) {
                double y_left = (t - (-diagonal/2) * cos_angle) / sin_angle + y_min + (y_max - y_min)/2;
                if (y_left >= y_min && y_left <= y_max) {
                    intersections.push_back(Point(x_min, y_left));
                }
            }

            // Right edge (x = x_max)
            if (std::abs(cos_angle) > 1e-10) {
                double y_right = (t - (diagonal/2) * cos_angle) / sin_angle + y_min + (y_max - y_min)/2;
                if (y_right >= y_min && y_right <= y_max) {
                    intersections.push_back(Point(x_max, y_right));
                }
            }

            // Bottom edge (y = y_min)
            if (std::abs(sin_angle) > 1e-10) {
                double x_bottom = (t - (-diagonal/2) * sin_angle) / cos_angle + x_min + (x_max - x_min)/2;
                if (x_bottom >= x_min && x_bottom <= x_max) {
                    intersections.push_back(Point(x_bottom, y_min));
                }
            }

            // Top edge (y = y_max)
            if (std::abs(sin_angle) > 1e-10) {
                double x_top = (t - (diagonal/2) * sin_angle) / cos_angle + x_min + (x_max - x_min)/2;
                if (x_top >= x_min && x_top <= x_max) {
                    intersections.push_back(Point(x_top, y_max));
                }
            }

            if (intersections.size() == 2) {
                hatch_lines.push_back(Line(intersections[0], intersections[1]));
            }
        }

        return hatch_lines;
    }

    std::string formatOutput(const std::vector<Line>& lines) {
        std::stringstream output;

        for (size_t i = 0; i < lines.size(); ++i) {
            const auto& line = lines[i];
            output << "Line " << (i + 1) << ": "
                   << "(" << std::fixed << std::setprecision(2) << line.start.x
                   << "," << line.start.y << ") -> "
                   << "(" << line.end.x << "," << line.end.y << ")\n";
        }

        return output.str();
    }
};