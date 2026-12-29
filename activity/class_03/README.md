# Class 03 activity: Thresholding and Filtering

This directory contains the exercises of class 03 of the Computational Vision course. The main goal is to explore image thresholding, convolution, and various filtering techniques for smoothing and edge detection.

## Objective

This set of exercises builds upon the fundamentals from laboratory 01. Each source file in the `src/` directory focuses on a specific task related to image filtering and analysis.

*   `exercise_01.cpp`: Implements convolution to find a pattern (template) within a larger image, prints its location, and displays a 50x50 crop of the found region with padding if necessary.
*   `exercise_02.cpp`: Applies Gaussian, mean, median, and mode smoothing filters with different window sizes to a dataset of cell images to improve thresholding results for cell segmentation. Compares the effectiveness of each filter.
*   `exercise_03.cpp`: Uses first and second derivative filters (e.g., Sobel, Laplacian) to enhance the nuclei and contours of cells. It also estimates the predominant gradient direction in the images.

The statements are in [`docs/exercises_list.md`](docs/exercises_list.md). Exercise 3 is not implemented yet: the program only shows the gray image.

## Prerequisites

1.  A C++17 compiler (e.g., g++) and `make`.
2.  `CMake` (version 3.10 or higher).
3.  The OpenCV library, including the development headers (`-devel` package).

Installation guides: [Fedora](../../docs/install/install_opencv_fedora.md), [Ubuntu](../../docs/install/install_opencv_ubuntu.md).

## Prepare the Cell Images

The repository has one cell image, `img/45701.jpg`. Exercises 2 and 3 ask for 100. There is no automatic download, because the site limits automatic access.

1.  Open the [project 20269 page](https://www.cellimagelibrary.org/pages/project_20269) of the Cell Image Library.
2.  Read the license and the credit of each image that you choose.
3.  Download 100 images to `img/cells/`. Create the folder first.
4.  Count the images with `make dataset`.

Git ignores `img/cells/`. Do not add these images to the repository.

Credit: `img/45701.jpg` is image CIL:45701 of the [Cell Image Library](https://www.cellimagelibrary.org/). It is in the public domain.

## How to Build the Exercises

Run the commands from the `class_03` directory. `make` with no target shows all the targets.

```bash
make build
```

This command runs CMake with the `Release` build type. The `build/` directory then contains `exercise_01`, `exercise_02` and `exercise_03`.

If you do not want to use `make`:

```bash
cmake -S . -B build
cmake --build build
```

## How to Run the Exercises

Give the number of the exercise in `EX`. The command compiles the program first, if necessary.

```bash
make run EX=02
```

Exercise 3 also accepts one image or one folder in `IMAGES`. The default is `img/45701.jpg`.

```bash
make run EX=03 IMAGES=img/cells
```

### Expected Result

| Program | Image | Result |
|---|---|---|
| `exercise_01` | `img/imagem.jpg` | Prints the position of the pattern. Three windows: the pattern, the match, and the 50x50 region |
| `exercise_02` | `img/45701.jpg` | Five windows: the original image and the four smoothing filters |
| `exercise_03` | `IMAGES` | One window with the gray image |

Press `q` in one of the windows to close a program. With a folder, another key shows the next image of exercise 3. The programs do not save files.

To remove the `build/` directory:

```bash
make clean
```
