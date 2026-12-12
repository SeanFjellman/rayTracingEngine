# Ray Tracing Engine
Author: Sean Fjellman

## Requirements
- Linux
- G++ with OpenMP support
- stb_image.h

## Compiling and Running

Navigate to the project directory and execute:

```bash
g++ -O3 -fopenmp main.cc -o raytracer
./raytracer
```

The renderer will generate image.ppm in the project directory.

## Optional PNG Conversion

```bash
python3 convertImage.py
```

## Optional Automated Execution

For users with Fish shell installed:

```bash
fish run
```