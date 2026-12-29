# Laboratory 03: Morphological Granulometry

This laboratory describes each image with a granulometric signature, and compares the signatures of different classes of materials.

The assignment is in [`docs/lab03_granulometria.pdf`](docs/lab03_granulometria.pdf).

The signature is not implemented yet: the function `granulometric_signature()` of `src/signatures.cpp` is empty, and `make run` stops with an error.

## Programs

| Program | What it does |
|---|---|
| `signatures` | Reads N images of each class in gray levels, with one size, and writes the signatures to `output/signatures.csv` |
| `charts` | Reads the CSV file and draws one chart for each class (all the images and the mean) and one chart with the means of all the classes |

## Prerequisites

1.  A C++17 compiler (e.g., g++), `make`, `curl` and `tar`.
2.  `CMake` (version 3.10 or higher).
3.  The OpenCV library, including the development headers (`-devel` package).

Installation guides: [Fedora](../../docs/install/install_opencv_fedora.md), [Ubuntu](../../docs/install/install_opencv_ubuntu.md).

## Prepare the Database

Run the commands from the `laboratory_03` directory. `make` with no target shows all the targets.

```bash
make dataset     # download KTH-TIPS (24 MB) to img/kth-tips/
make classes     # list the 10 classes
```

[KTH-TIPS](https://www.csc.kth.se/cvap/databases/kth-tips/) has 81 images of 200 x 200 pixels for each class. The site gives no license, so Git ignores `img/`. Do not add the images to the repository.

## How to Run

```bash
make run CLASSES="<class> <class> <class>"
make charts
```

You can also write the values in the first lines of the `Makefile`. Then `make run` is sufficient.

| Variable | Default | Meaning |
|---|---|---|
| `CLASSES` | empty | The classes. The assignment asks for 3 or more |
| `IMAGES_PER_CLASS` | 10 | The assignment asks for 10 to 20 |
| `SIZE` | 200 | Width and height of the images, in pixels |

The program uses the first images of each class in alphabetical order of the file name. The name contains the scale of the photo (`scale_N`), so the first 10 images do not contain all the scales.

### Expected Result

The programs open no window. `make run` prints the number of images of each class. The results are files in `output/`:

| File | Contents |
|---|---|
| `signatures.csv` | One line for each point: `class,image,scale,value` |
| `charts/class_<class>.png` | The signature of each image and the mean of the class |
| `charts/means.png` | The mean signature of each class |

`make clean` removes the `build/` directory. The database and the results stay.
