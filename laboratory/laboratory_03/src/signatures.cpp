#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

// One point of a signature.
struct SignaturePoint {
    double scale;
    double value;
};

struct Sample {
    string class_name;
    string image_name;
    Mat gray;
};

// Receives one image in gray levels (CV_8U) and returns its signature.
vector<SignaturePoint> granulometric_signature(const Mat& gray) {
    (void)gray;

    // TODO(user): #30

    return {};
}

// Reads the first images of a class, in alphabetical order, in gray levels and with one size.
bool read_class(const string& dataset_dir, const string& class_name, size_t image_count, int size, vector<Sample>& samples) {
    filesystem::path class_dir = filesystem::path(dataset_dir) / class_name;
    if (!filesystem::is_directory(class_dir)) {
        cerr << "Error: The class '" << class_name << "' does not exist in " << dataset_dir << endl;
        return false;
    }

    vector<filesystem::path> files;
    for (const auto& entry : filesystem::directory_iterator(class_dir)) {
        if (entry.path().extension() == ".png") {
            files.push_back(entry.path());
        }
    }
    sort(files.begin(), files.end());

    if (files.size() < image_count) {
        cerr << "Error: The class '" << class_name << "' has only " << files.size() << " images." << endl;
        return false;
    }
    files.resize(image_count);

    for (const auto& file : files) {
        Mat gray = imread(file.string(), IMREAD_GRAYSCALE);
        if (gray.empty()) {
            cerr << "Error: Could not read the image at path: " << file.string() << endl;
            return false;
        }

        if (gray.size() != Size(size, size)) {
            resize(gray, gray, Size(size, size), 0, 0, gray.cols > size ? INTER_AREA : INTER_LINEAR);
        }
        samples.push_back({class_name, file.stem().string(), gray});
    }

    cout << class_name << ": " << files.size() << " images, " << size << " x " << size << " pixels" << endl;
    return true;
}

// One line for each point: class,image,scale,value
bool write_csv(const string& csv_path, const vector<Sample>& samples, const vector<vector<SignaturePoint>>& signatures) {
    ofstream csv(csv_path);
    csv << "class,image,scale,value\n";
    csv.precision(10);

    for (size_t i = 0; i < samples.size(); i++) {
        for (const auto& point : signatures[i]) {
            csv << samples[i].class_name << ',' << samples[i].image_name << ',' << point.scale << ',' << point.value << '\n';
        }
    }

    csv.close();
    return !csv.fail();
}

int main(int argc, char** argv) {
    if (argc < 6) {
        cerr << "Usage: " << argv[0] << " <dataset folder> <CSV file> <images per class> <size> <class>..." << endl;
        return 2;
    }

    string dataset_dir = argv[1];
    string csv_path = argv[2];
    int image_count = atoi(argv[3]);
    int size = atoi(argv[4]);

    if (image_count <= 0 || size <= 0) {
        cerr << "Error: The number of images and the size must be integers greater than 0." << endl;
        return 2;
    }

    vector<Sample> samples;
    for (int i = 5; i < argc; i++) {
        if (!read_class(dataset_dir, argv[i], image_count, size, samples)) {
            return 1;
        }
    }

    vector<vector<SignaturePoint>> signatures;
    for (const auto& sample : samples) {
        signatures.push_back(granulometric_signature(sample.gray));

        if (signatures.back().empty()) {
            cerr << "Error: The signature is missing. Write the function granulometric_signature() in src/signatures.cpp." << endl;
            return 1;
        }
    }

    if (!write_csv(csv_path, samples, signatures)) {
        cerr << "Error: Could not write the file: " << csv_path << endl;
        return 1;
    }

    cout << "Saved: " << csv_path << endl;
    return 0;
}
