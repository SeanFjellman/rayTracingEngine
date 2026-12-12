# Ray Tracing Engine
Author: Sean Fjellman

## Requirements
- G++ with OpenMP support
- stb_image.h

## Compiling and Running
Navigate to the project directory and execute:

```bash
g++ -O3 -fopenmp main.cc -o raytracer
./raytracer
```

The renderer will ask if you want to save rendered image.

## Optional PNG Conversion
```bash
python3 convertImage.py
```

## I use fish not bash
For users with Fish shell installed:
```bash
fish run
```