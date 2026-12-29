# Laboratory 02: Plate Detection with the Hough Transform

This laboratory finds the plates in 100 images of food with a Hough transform for circles, written in C++. OpenCV reads the images, filters them and finds the edges.

The assignment is in [`docs/lab02_hough_pratos.pdf`](docs/lab02_hough_pratos.pdf).

## What the Program Does

`src/main.cpp` reads each image and makes three versions of it: gray, Gaussian filter (9x9) and median filter (5x5). For each version, it runs the transform with 6 radius ranges between 190 and 220 pixels, and draws the circles on the original image.

The result is 18 images for each input image:

```
img/output/<gray|gaussian|median>/<image>_<minimum radius>_<maximum radius>.jpg
```

## Prerequisites

1.  A C++17 compiler (e.g., g++), `make` and `unzip`.
2.  `CMake` (version 3.10 or higher).
3.  The OpenCV library, including the development headers (`-devel` package).

Installation guides: [Fedora](../../docs/install/install_opencv_fedora.md), [Ubuntu](../../docs/install/install_opencv_ubuntu.md).

## How to Run

Run the commands from the `laboratory_02` directory. `make` with no target shows all the targets. The commands below compile the program, extract `img/sel_data.zip` and create the output folders.

```bash
make run                        # image 0
make run IMAGES="0 5 12"        # some images, one after the other
make run-all JOBS=8             # the 100 images, 8 processes at the same time
make run-all IMAGES="0 1 2"     # some images, in parallel
```

The images have the numbers 0 to 100. Number 44 does not exist, so there are 100 images.

The program opens no window: look at the files in `img/output/`. If an image cannot be read or saved, the program shows an error and its exit code is not zero.

### Time and Memory

Measured on a PC with 16 threads, with the `Release` build type, which is the default here:

| Command | Time | Memory |
|---|---|---|
| `make run` (1 image) | 13 s | |
| `make run-all JOBS=8`, 8 images | 35 s | 0.5 GB in total |

With 8 processes, each image takes 22 to 35 s, because the processes share the processor. For the 100 images, this gives about 6 to 8 minutes (an estimate, not a measurement).

### Without make

```bash
cmake -S . -B build
cmake --build build
unzip -n img/sel_data.zip -d img
mkdir -p img/output/gray img/output/gaussian img/output/median
./build/main 0 5 12
```

## Visual Classification

[`classification.csv`](classification.csv) has one line for each image. Write the category and, if necessary, a note:

| Category | Meaning in the assignment |
|---|---|
| `correct` | The main plate has a good circle |
| `partial` | There is a detection, but the position, the radius or the number of circles is only partly good |
| `incorrect` | There is no detection, or it is clearly wrong |

## Clean

```bash
make clean           # remove build/ and the extracted images
make clean-output    # remove img/output/
```
