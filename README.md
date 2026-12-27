# computer-vision

Course work on computer vision, PPG-CC 2026.1. The code is in C++ with OpenCV.

## Contents

| Folder | Assignment |
|---|---|
| [`laboratory/laboratory_01`](laboratory/laboratory_01/README.md) | Introduction to OpenCV |
| `activities/class_03` | Thresholding and filtering |
| `laboratory/laboratory_02` | Plate detection with the Hough transform |
| `project` | Stock control with an ESP32-CAM |
| [`docs`](docs) | OpenCV installation guides |

## Build

You need a C++17 compiler, CMake 3.10 or later, and the development files of
OpenCV 4. Installation: [Fedora](docs/install/install_opencv_fedora.md),
[Ubuntu](docs/install/install_opencv_ubuntu.md).

Each assignment is a separate CMake project. Run the commands from its folder,
because the programs read the images from the relative path `img/`:

```bash
cd laboratory/laboratory_01
cmake -S . -B build
cmake --build build
./build/exercise_01
```

Press `q` in the image window to close a program.
