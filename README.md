# computer-vision

Course work on computer vision, PPG-CC 2026.1. The code is in C++ with OpenCV.

## Contents

| Folder | Contents | Command |
|---|---|---|
| [`laboratory/laboratory_01`](laboratory/laboratory_01/README.md) | Introduction to OpenCV | `make laboratory-01-run EX=02` |
| `activity/class_03` | Thresholding and filtering | `make activity-03-run EX=02` |
| `laboratory/laboratory_02` | Plate detection with the Hough transform | `make laboratory-02-run` |
| `laboratory/laboratory_03` | Morphological granulometry | `make laboratory-03-run` |
| `project` | Stock control with an ESP32-CAM | |
| `notes` | Class notes, in Portuguese | |
| [`docs`](docs) | OpenCV installation guides | |

A folder with no link is not in this branch yet.

## Requirements

You need `make`, a C++17 compiler, CMake 3.10 or later, and the development
files of OpenCV 4. Installation: [Fedora](docs/install/install_opencv_fedora.md),
[Ubuntu](docs/install/install_opencv_ubuntu.md).

## Run an assignment

Run the commands from the root of the repository. `make` with no target lists
the assignments that are present. Each command compiles the program first.

```bash
make                             # list the assignments
make laboratory-01-help          # list the targets of one assignment
make laboratory-01-build         # compile only
make laboratory-01-run EX=06     # compile and run exercise 6
make laboratory-01-clean         # remove the build folder
```

You can also run `make` from the folder of the assignment. These commands are
equivalent:

```bash
make laboratory-01-run EX=06
make -C laboratory 01-run EX=06
make -C laboratory/laboratory_01 run EX=06
```

The README of each assignment describes its parameters, its images and the
expected result.
