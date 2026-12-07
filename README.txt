Mandelbrot Set Project
======================

Files
-----
main.cpp          Creates the SFML window, handles input, and draws the scene.
ComplexPlane.h    Declares the ComplexPlane class and required constants.
ComplexPlane.cpp  Implements the Mandelbrot calculation, mapping, zoom, and colors.
Makefile          Builds the project on Linux with SFML 2.x.

Linux requirements
------------------
Install a C++ compiler, make, and SFML 2 development libraries.

Ubuntu/Debian:
    sudo apt update
    sudo apt install g++ make libsfml-dev fonts-dejavu-core

Build:
    make

Run:
    ./mandelbrot

Controls
--------
Left mouse button: zoom in and center on the clicked point.
Right mouse button: zoom out and center on the clicked point.
Escape: close the program.
Window close button: close the program.

Notes
-----
The program uses a half-desktop-resolution window to reduce the time needed
to calculate each pixel. It uses the conventional Mandelbrot sequence
z(0) = 0 and z(n+1) = z(n)*z(n) + c, with a maximum of 64 iterations.
Pixels that remain bounded for all 64 iterations are black; other pixels
are colored according to their escape iteration count.

Before submitting, test the program on the course Linux environment, add
your partner's name in the comments if this is a group project, and upload
the source to your group's GitHub repository as required by the assignment.
