# DSA Major Assignment: Implement Map Structure

## Descriptions
This project implement Map Structure using Sequential Storage Structure, Linked Storage Structure and AVL Tree.
This project is only a major assignment for Data Structure and Algorithm and not planned to be maintained for a long time.

## Binary releases
For Windows, you can download a binary release [here](../../releases). 
For other OSes, please build it yourself.

## Build
This project supports CMake. To build, you only need C++11 and CMake, and build as usual.
Please read [Special Settings](#special-settings) to avoid annoying problems if happen.

### Requirements
This program uses C++11 and has been tested on:
- GCC 15.2.0 x86_64-w64-mingw32 (ucrt64)
- CMake 4.32
- GNU Make 4.4.1

You can see the settings I have used in the file [CMakePresets.json](CMakePresets.json) that I intentionally leave in the commit.

### Dependencies
None

### Special settings
- There are three implementations of Map structure in this project. To choose between them, please add `-DImplementation=[choose SequentialMap/LinkedMap/AVLTreeMap]` when run `cmake`. It will default to SequentialMap without settings.
- If you use my preset, notice that it defaults to `Debug` mode.
- The executable when generated will be placed in the root folder of this project for easy interaction.