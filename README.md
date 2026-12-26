# computer-vision

Course work on computer vision, PPG-CC 2026.1. The code is in C++ with OpenCV.

## Contents

| Folder | Assignment | State |
|---|---|---|
| [`laboratory/laboratory_01`](laboratory/laboratory_01/README.md) | Introduction to OpenCV | Delivered, with corrections to make (#8) |
| `activities/class_03` | Thresholding and filtering | In progress in `feature/activity-class-03` (#12) |
| `laboratory/laboratory_02` | Plate detection with the Hough transform | In progress in `feature/laboratory-02` (#16) |
| `project` | Stock control with an ESP32-CAM | Documents only, in `feature/project` (#21) |
| [`docs`](docs) | OpenCV installation guides | |

## Build

You need a C++17 compiler, CMake 3.10 or later, and the development files of
OpenCV 4. Installation: [Fedora](docs/instalacao_gpp_opencv_fedora.md),
[Ubuntu](docs/instalacao_gpp_opencv_ubuntu.pdf).

Each assignment is a separate CMake project. Run the commands from its folder,
because the programs read the images from the relative path `img/`:

```bash
cd laboratory/laboratory_01
cmake -S . -B build
cmake --build build
./build/exercise_01
```

Press `q` in the image window to close a program.
