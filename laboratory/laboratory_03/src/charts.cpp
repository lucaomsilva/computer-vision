// Draws the charts of the signatures: one for each class (the curve of each
// image and the mean curve), and one with the mean curves of all the classes.
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

typedef map<double, double> Curve;             // scale -> value
typedef map<string, map<string, Curve>> Data;  // class -> image -> curve

struct Line {
    Curve curve;
    Scalar color;
    int thickness;
    string label;  // An empty label does not appear in the legend.
};

const Size CHART_SIZE(1000, 640);
const Rect PLOT(100, 60, 660, 500);
const Scalar BLACK(40, 40, 40), GRAY(200, 200, 200), LIGHT_GRAY(235, 235, 235);
const vector<Scalar> COLORS = {
    Scalar(180, 119, 31), Scalar(14, 127, 255), Scalar(44, 160, 44), Scalar(40, 39, 214), Scalar(189, 103, 148),
    Scalar(75, 86, 140), Scalar(194, 119, 227), Scalar(127, 127, 127), Scalar(34, 189, 188), Scalar(207, 190, 23)};

bool read_number(const string& text, double& number) {
    istringstream stream(text);
    return (stream >> number) && stream.eof() && isfinite(number);
}

bool read_csv(const string& path, Data& data) {
    ifstream csv(path);
    if (!csv) {
        cerr << "Error: Could not read the file: " << path << ". Run first: make run" << endl;
        return false;
    }

    string text;
    getline(csv, text);
    if (text != "class,image,scale,value") {
        cerr << "Error: The first line of " << path << " must be: class,image,scale,value" << endl;
        return false;
    }

    for (int number = 2; getline(csv, text); number++) {
        vector<string> fields;
        string field;
        istringstream stream(text);
        while (getline(stream, field, ',')) {
            fields.push_back(field);
        }

        double scale, value;
        if (fields.size() != 4 || !read_number(fields[2], scale) || !read_number(fields[3], value)) {
            cerr << "Error: Line " << number << " of " << path << " is not valid: " << text << endl;
            return false;
        }
        data[fields[0]][fields[1]][scale] = value;
    }

    if (data.empty()) {
        cerr << "Error: " << path << " has no signatures." << endl;
        return false;
    }
    return true;
}

Curve mean_curve(const map<string, Curve>& curves) {
    Curve sum;
    map<double, int> count;
    for (const auto& image : curves) {
        for (const auto& point : image.second) {
            sum[point.first] += point.second;
            count[point.first]++;
        }
    }
    for (auto& point : sum) {
        point.second /= count[point.first];
    }
    return sum;
}

string format_number(double number) {
    ostringstream stream;
    stream.precision(4);
    stream << (abs(number) < 1e-12 ? 0.0 : number);
    return stream.str();
}

// Returns a step of 1, 2 or 5 times a power of 10, for about 6 marks on an axis.
double axis_step(double range) {
    double power = pow(10.0, floor(log10(range / 6)));
    for (double factor : {1.0, 2.0, 5.0}) {
        if (range / (factor * power) <= 8) {
            return factor * power;
        }
    }
    return 10 * power;
}

void draw_text(Mat& image, const string& text, Point center, double scale = 0.45) {
    int baseline = 0;
    Size size = getTextSize(text, FONT_HERSHEY_SIMPLEX, scale, 1, &baseline);
    putText(image, text, Point(center.x - size.width / 2, center.y + size.height / 2), FONT_HERSHEY_SIMPLEX, scale, BLACK, 1, LINE_AA);
}

Mat draw_chart(const string& title, const vector<Line>& lines) {
    double min_x = INFINITY, max_x = -INFINITY, min_y = INFINITY, max_y = -INFINITY;
    for (const auto& line : lines) {
        for (const auto& point : line.curve) {
            min_x = min(min_x, point.first);
            max_x = max(max_x, point.first);
            min_y = min(min_y, point.second);
            max_y = max(max_y, point.second);
        }
    }
    if (max_x == min_x) { min_x -= 1; max_x += 1; }
    if (max_y == min_y) { min_y -= 1; max_y += 1; }

    double step_x = axis_step(max_x - min_x), step_y = axis_step(max_y - min_y);
    min_y = floor(min_y / step_y) * step_y;
    max_y = ceil(max_y / step_y) * step_y;

    auto to_pixel = [&](double x, double y) {
        return Point(cvRound(PLOT.x + (x - min_x) / (max_x - min_x) * PLOT.width),
                     cvRound(PLOT.y + PLOT.height - (y - min_y) / (max_y - min_y) * PLOT.height));
    };

    Mat chart(CHART_SIZE, CV_8UC3, Scalar(255, 255, 255));
    draw_text(chart, title, Point(PLOT.x + PLOT.width / 2, 30), 0.7);
    draw_text(chart, "scale", Point(PLOT.x + PLOT.width / 2, PLOT.y + PLOT.height + 55), 0.55);
    draw_text(chart, "value", Point(PLOT.x - 50, PLOT.y - 20), 0.55);

    for (int i = (int)ceil(min_x / step_x - 1e-9); i * step_x <= max_x + step_x * 1e-9; i++) {
        Point p = to_pixel(i * step_x, min_y);
        line(chart, p, Point(p.x, PLOT.y), LIGHT_GRAY);
        draw_text(chart, format_number(i * step_x), Point(p.x, p.y + 20));
    }
    for (int i = (int)round(min_y / step_y); i * step_y <= max_y + step_y * 1e-9; i++) {
        Point p = to_pixel(min_x, i * step_y);
        line(chart, p, Point(PLOT.x + PLOT.width, p.y), LIGHT_GRAY);
        draw_text(chart, format_number(i * step_y), Point(p.x - 45, p.y));
    }
    rectangle(chart, PLOT, GRAY);

    int legend_y = PLOT.y + 15;
    for (const auto& item : lines) {
        vector<Point> points;
        for (const auto& point : item.curve) {
            points.push_back(to_pixel(point.first, point.second));
        }
        polylines(chart, points, false, item.color, item.thickness, LINE_AA);
        if (points.size() == 1) {
            circle(chart, points[0], 3, item.color, FILLED, LINE_AA);
        }

        if (!item.label.empty()) {
            int x = PLOT.x + PLOT.width + 20;
            line(chart, Point(x, legend_y), Point(x + 30, legend_y), item.color, item.thickness, LINE_AA);
            putText(chart, item.label, Point(x + 40, legend_y + 5), FONT_HERSHEY_SIMPLEX, 0.45, BLACK, 1, LINE_AA);
            legend_y += 25;
        }
    }
    return chart;
}

bool save_chart(const string& path, const Mat& chart) {
    if (!imwrite(path, chart)) {
        cerr << "Error: Could not save the chart at path: " << path << endl;
        return false;
    }
    cout << "Saved: " << path << endl;
    return true;
}

int main(int argc, char** argv) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <CSV file> <output folder>" << endl;
        return 2;
    }

    Data data;
    if (!read_csv(argv[1], data)) {
        return 1;
    }

    string output_dir = string(argv[2]) + "/";
    vector<Line> means;

    for (const auto& item : data) {
        Scalar color = COLORS[means.size() % COLORS.size()];
        Curve mean = mean_curve(item.second);

        vector<Line> lines;
        for (const auto& image : item.second) {
            lines.push_back({image.second, GRAY, 1, lines.empty() ? "images" : ""});
        }
        lines.push_back({mean, color, 3, "mean"});
        means.push_back({mean, color, 2, item.first});

        string title = item.first + " (" + to_string(item.second.size()) + " images)";
        if (!save_chart(output_dir + "class_" + item.first + ".png", draw_chart(title, lines))) {
            return 1;
        }
    }

    return save_chart(output_dir + "means.png", draw_chart("Mean signature of each class", means)) ? 0 : 1;
}
