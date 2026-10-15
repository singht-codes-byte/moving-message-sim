# moving-message-sim

A small C++/raylib application for composing and animating LED-style moving text messages.

## Overview

`moving-message-sim` is a desktop simulation of a scrolling LED message display. It allows you to:

- create messages using a glyph-based editor
- preview the message as it scrolls across a virtual LED grid
- save and reopen message data from binary files
- experiment with custom character layouts inspired by LED matrix displays

The project is built with CMake and uses the `raylib` graphics library for rendering.

![Image](demo1.png)

## Features

- LED-style message rendering with animated horizontal scrolling
- Message composer for character selection and editing
- Built-in glyph groups:
  - General characters
  - Half characters
  - Matra characters
  - Special characters
- Space and delete controls for message editing
- Save/load support for persisted message files
- Simple menu-driven UI for navigation between editor and display modes

## Requirements

- CMake 3.25 or newer
- C++17 compiler
- Windows environment with MSVC toolchain (project is configured for the bundled Windows raylib library)
- Git for cloning the repository

## Build Instructions

1. Clone the repository:

   ```bash
   git clone https://github.com/singht-codes-byte/moving-message-sim.git
   cd moving-message-sim
   ```

2. Configure the project with CMake:

   ```bash
   cmake -S . -B build -G "Visual Studio 17 2022"
   ```

   If you prefer a different generator, you may use another supported CMake generator, but the project is set up for the Windows/MSVC toolchain used in this repository.

3. Build the project:

   ```bash
   cmake --build build --config Debug
   ```

4. Run the executable:

   ```bash
   .\build\Debug\MOVINGMSG.exe
   ```

   Or open the generated Visual Studio solution from the `build` directory.

## Project Structure

```text
.
├── CMakeLists.txt
├── README.md
├── source_groups.cmake
├── build/
├── libs/
│   └── raylib-6.0_win64_msvc16/
└── src/
    ├── main.cpp
    ├── MenuContext.h
    ├── MovingMessageComposer.h
    ├── MovingMessageHandler.h
    ├── hfont.h
    └── ...
```

## Usage

1. Launch the application.
2. Choose an action from the main menu.
3. Use the character palette to build your message.
4. Save the message if desired.
5. Run the animation to preview the moving LED display.
