# Homework #4: Whack-a-Mole and Race Conditions

* Author: Jonathan Boozel
* Class: CS452 Section #2
* Semester: Fall

## Overview

This program simulates a multi-threaded Whack-a-Mole game using POSIX threads and the FLTK graphics library (with optional text mode when `DISPLAY` is unset or empty). Producer threads create moles and insert them into a thread-safe bounded queue built on top of the double-ended queue, while consumer threads retrieve moles from the queue and whack them.

## Steps to Compile

To properly compile this program, you must first ensure that you have opened a terminal
that is running within the source files directory. 
* To build `./wam`, type **`make`** into the command line.
* To run in text mode without an X11 display, type **`DISPLAY= ./wam`** into the command line.
* To run with Valgrind and suppress FLTK, use `vg` suppression script against `./wam` by typing **`./vg`** into the command line.
* To remove compiled binaries, object files, and `.d` files, type **`make clean`** into the command line.

## Results 

After running 'DISPLAY= ./wam', the program seems to run as expected and displays the correct text output
within the terminal. The threads are working as intended and there's nothing that seems to be broken or
works incorrectly.

Running the program through the Valgrind command './vg' confirmed that it has zero definite memory leaks, and the remaining
allocated memory that is marked as "reachable" is suppressed via the valgrind command.

----------
