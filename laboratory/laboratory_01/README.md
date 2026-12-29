# Laboratory 01: Introduction to OpenCV

This directory contains the first set of exercises for the Computational Vision course. The main goal is to set up a C++/OpenCV development environment and practice fundamental image processing operations.

## Objective

The exercises are designed to provide a hands-on introduction to the OpenCV library. Each file focuses on a specific basic task:

*   `main.cpp`: A simple test program to verify that the OpenCV installation and compilation toolchain are working correctly. It creates and displays a solid green image.
*   `exercise_01.cpp`: Loads an image from a file, prints its properties (width, height, and number of channels) to the console, and displays it.
*   `exercise_02.cpp`: Loads a color image, converts it to grayscale, and displays both the original and the grayscale versions side-by-side in a single window.
*   `exercise_03.cpp`: Converts an image to grayscale and prompts the user to enter (x, y) coordinates to retrieve and print the pixel intensity at that specific point.
*   `exercise_04.cpp`: Loads an image, converts it to grayscale, computes its negative, and displays both the grayscale and negative images side-by-side.
*   `exercise_05.cpp`: Applies a binary threshold to a grayscale image, converting it to a black-and-white image.
*   `exercise_06.cpp`: Applies a quantization on a grayscale image (128, 64, 16 and 4), converting it to a black-and-white image.
*   `exercise_07.cpp`: Demonstrates resolution loss by downsampling and then upsampling an image.
*   `exercise_08.cpp`: Shows the combined effect of resolution reduction and color quantization on an image.

## Prerequisites

Before you can build and run these exercises, you need to have the following software installed on your system:

1.  A C++17 compiler (e.g., g++) and `make`.
2.  `CMake` (version 3.10 or higher).
3.  The OpenCV library, including the development headers (`-devel` package).

For detailed installation instructions on Fedora, please refer to the guide in this repository:
[`install tools in fedora`](../../docs/install/install_opencv_fedora.md)

For Ubuntu, use this [`docs`](../../docs/install/install_opencv_ubuntu.md).

## How to Build the Exercises

Run the commands from the `laboratory_01` directory. `make` with no target shows all the targets.

```bash
make build
```

This command runs CMake with the `Release` build type. The `build/` directory then contains `main` and the programs `exercise_01` to `exercise_08`.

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

To check the OpenCV installation, run `make test`. It shows a green window.

Without `make`, run the program from the `laboratory_01` directory, because the programs read the image from the relative path `img/imagem.jpg`:

```bash
./build/exercise_02
```

### Expected Result

| Program | Result | How to close it |
|---|---|---|
| `main` (`make test`) | One green window | Press any key in the window |
| `exercise_01`, `02`, `04`, `05`, `06` | One window | Press `q` in the window |
| `exercise_03` | Asks for x and y in the terminal and prints the intensity; no window | It stops alone |
| `exercise_07`, `08` | Three windows | Press `q` in one of the windows |

The programs do not save files. Keep the focus on an image window when you press the key: the terminal does not receive it.

To remove the `build/` directory:

```bash
make clean
```
