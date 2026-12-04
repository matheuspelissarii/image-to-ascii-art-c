# Image to ASCII Art – C

Project developed at **PUCPR** with the goal of building, from scratch, a program in C capable of converting an image into **ASCII Art**, reading the file directly at the byte level and without relying on any external image-processing library.

The program opens an image in the **PPM (P6)** format, validates its header, reads the dimensions and the color of every pixel, converts each one to a grayscale value, and maps that brightness to a text character. The result is saved to a `.txt` file with the image redrawn using only characters.

The biggest challenge was working at a low level: interpreting a binary file byte by byte, dynamically allocating the memory needed to hold the whole image, and turning thousands of RGB pixels into characters that still preserve the shape of the original picture.

## Project stages

- Reading and validating PPM files (checking the `P6` magic number)
- Extracting width, height, and maximum color value from the header
- Dynamic memory allocation (`malloc`) to store the pixel data
- Conversion of each RGB pixel to a grayscale value
- Mapping of the brightness to a character from an ASCII scale
- Generation of the output text file
- Error handling (missing file, invalid format, failure to create the output)

## Technologies

- C
- File handling
- Dynamic memory allocation
- Image processing
- Binary files
- Algorithms

## Features

- Reads **binary PPM (P6)** images
- Asks for the image file name at runtime
- Validates the file format before processing
- Converts color to grayscale and then to ASCII characters
- Saves the ASCII Art to a text file and shows its name when finished
- Clear error messages for each failure case

## Repository structure

```
.
├── ASCII.c        # Source code
├── imagem.ppm     # Example input image (450x300)
└── README.md
```

## How to run

```bash
gcc ASCII.c -o ASCII
./ASCII
```

On Windows:

```bash
gcc ASCII.c -o ASCII.exe
ASCII.exe
```

## How to use

1. Run the program.
2. When prompted, type the name of the PPM image (e.g. `imagem.ppm`).
3. The program validates the file and processes every pixel.
4. Open the generated `.txt` file to see the result.

Example:

```
Digite o nome da imagem PPM: imagem.ppm
ASCII Art salvo em imagem.txt
```

> The program interface and messages are in Portuguese.
> Tip: view the output with a monospaced font and a small font size so the proportions of the image are preserved.

## How it works

| Step                | Responsibility                                                              |
|---------------------|-----------------------------------------------------------------------------|
| Open file           | Opens the PPM file with `fopen` and reports an error if it cannot be read  |
| Validate header     | Reads the format (`P6`), the width, height, and maximum value              |
| Read pixels         | Allocates memory and loads the RGB data of the whole image                 |
| Convert to gray     | Turns each pixel into a single brightness value                            |
| Map to characters   | Uses the brightness as an index into the ASCII character scale             |
| Write output        | Saves the resulting rows of characters to a text file                      |

## Converting other images to PPM

The program only accepts the binary PPM format. Any image can be converted beforehand, for example with ImageMagick:

```bash
magick input.jpg output.ppm
```

## Context

Academic project developed at **PUCPR**.
