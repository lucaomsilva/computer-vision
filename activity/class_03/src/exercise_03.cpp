#include <filesystem>
#include <iostream>
#include <string>
#include <vector>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

// Returns the image files of a folder in alphabetical order, or the path itself if it is a file.
vector<string> list_images(const string& path) {
    vector<string> images;

    if (filesystem::is_regular_file(path)) {
        images.push_back(path);
        return images;
    }

    if (!filesystem::is_directory(path)) {
        cerr << "Error: '" << path << "' does not exist. README.md tells how to download the cell images." << endl;
        return images;
    }

    for (const auto& entry : filesystem::directory_iterator(path)) {
        if (entry.is_regular_file() && haveImageReader(entry.path().string())) {
            images.push_back(entry.path().string());
        }
    }
    sort(images.begin(), images.end());

    if (images.empty()) {
        cerr << "Error: '" << path << "' has no images. README.md tells how to download the cell images." << endl;
    }
    return images;
}

int main(int argc, char** argv) {
    // One image or one folder with images.
    string path = argc > 1 ? argv[1] : "img/45701.jpg";

    vector<string> images = list_images(path);
    if (images.empty()) {
        return 1;
    }

    for (const string& image_path : images) {
        Mat gray_image = imread(image_path, IMREAD_GRAYSCALE);

        if (gray_image.empty()) {
            cerr << "Error: Could not read the image at path: " << image_path << endl;
            return 1;
        }

        cout << "Image loaded successfully: " << image_path << endl;

        // TODO(user): #14, exercise 3 of docs/exercises_list.md

        imshow("Gray Image", gray_image);

        // 'q' stops the program; another key shows the next image.
        int key = waitKey(0);
        while (images.size() == 1 && key != 'q') {
            key = waitKey(0);
        }
        if (key == 'q') {
            break;
        }
    }

    destroyAllWindows();

    return 0;
}
