## How It Works

ElsBuffRemapping does **not** perform data mining, memory reading, packet inspection, or game-process injection.

The application works exclusively by analyzing the **visual information displayed on the screen**.

It does not access or modify the internal game memory and does not communicate with the game process to retrieve buff information.

The basic workflow is:

```text
Game Screen
     │
     ▼
Screen Capture
     │
     ▼
Visual Analysis
     │
     ▼
Buff Detection
     │
     ▼
Remapping / Configuration

# ElsBuffRemapping

External buff remapping utility for **ElsOverlay**.

This project is designed to work alongside [ElsOverlay](https://github.com/FungYang/ElsOverlay) and provides a dedicated interface for configuring and managing buff remapping.

---

## Overview

`ElsBuffRemapping` is a standalone Qt application designed to handle buff remapping separately from the main ElsOverlay application.

The application is intended to be launched by ElsOverlay when the user opens the **Buff Tracker** configuration.

The separation between the two projects allows the main overlay to remain focused on displaying and tracking buffs, while this application handles the configuration and remapping interface.

---

## Relationship with ElsOverlay

This project is an external companion application for:

**ElsOverlay**

https://github.com/FungYang/ElsOverlay

ElsOverlay launches this executable when the user selects:

> Buff Tracker → Configura

The two projects are therefore intended to be used together.

### Architecture

```text
ElsOverlay
    │
    │ launches
    ▼
ElsBuffRemapping.exe
    │
    ├── Config
    ├── Core
    ├── Models
    ├── Scanner
    └── UI
```

The main ElsOverlay application is responsible for the overlay and in-game visualization, while ElsBuffRemapping provides the external configuration/remapping interface.

---

## Features

- Buff remapping configuration
- Buff area selection
- Dedicated configuration UI
- Separation between configuration and overlay logic
- Qt-based Windows application
- Designed to be used as an external executable by ElsOverlay

---

## Project Structure

The project is organized into several logical components.

### `Config`

Contains configuration-related functionality.

This area is responsible for handling configuration data used by the remapping system.

---

### `Core`

Contains the main application logic.

The core layer handles the operations required by the remapping system independently from the user interface.

---

### `Models`

Contains the data structures used by the application.

Models represent the configuration and buff-related information used by the rest of the application.

---

### `Scanner`

Contains functionality related to scanning and identifying buff information.

This layer is separated from the UI so that scanning logic can remain independent from the configuration interface.

---

### `UI`

Contains user-interface related components.

This includes the configuration windows and controls used to configure buff areas and remapping.

---

## Main Components

### Buff Area Selector

`BuffAreaSelector` provides the interface used to select and configure the area associated with buffs.

It is used by the configuration UI to define the region that should be associated with the buff system.

---

### Main Window

`MainWindow` provides the main configuration interface of the application.

It acts as the entry point for the user when the external executable is launched.

---

## Requirements

The project is developed using:

- C++
- Qt 6
- CMake
- Windows

A Qt 6 development environment is required to build the project from source.

---

## Building

Clone the repository:

```bash
git clone https://github.com/FungYang/ElsBuffRemapping.git
```

Enter the project directory:

```bash
cd ElsBuffRemapping
```

Configure the project with CMake and build it using a Qt 6 compatible compiler.

For Qt Creator, open the project's:

```text
CMakeLists.txt
```

and configure a suitable Qt 6 kit.

---

## Using with ElsOverlay

For normal use, `ElsBuffRemapping.exe` should be placed alongside the ElsOverlay executable.

ElsOverlay expects the external executable to be available in its application directory.

The main application launches:

```text
buffoverla.exe
```

when the Buff Tracker configuration button is pressed.

Therefore, when packaging the application, make sure the executable name and location match what ElsOverlay expects.

---

## Recommended Deployment

When building a Release version with Qt on Windows, the required Qt runtime libraries should be deployed together with the executable.

A typical deployment directory should contain the executable and its required Qt DLLs/plugins.

For example:

```text
ElsOverlay/
│
├── ElsOverlay.exe
├── buffoverla.exe
│
├── Qt6Core.dll
├── Qt6Gui.dll
├── Qt6Widgets.dll
│
└── platforms/
    └── qwindows.dll
```

The exact files depend on the Qt modules used by the build.

`windeployqt` can be used to deploy the required Qt runtime files.

---

## Development

The project is intentionally separated into logical layers:

```text
Config
Core
Models
Scanner
UI
```

This makes it possible to modify the scanning/remapping logic without unnecessarily coupling it to the user interface.

---

## Relation to the Main Overlay

ElsBuffRemapping is **not intended to replace ElsOverlay**.

It is a companion project.

Use:

**ElsOverlay**

for:

- Main overlay
- Skill cooldowns
- Buff visualization
- Distance guides
- Atma tracking
- Transcendence tracking
- Main configuration menu

Use:

**ElsBuffRemapping**

for:

- Buff remapping
- Buff area configuration
- Buff-related external configuration

---

## License

No license has currently been specified for this repository.

If you plan to redistribute or modify the project, check the repository for future license information.

---

## Author

Created by **FungYang**.

GitHub:

https://github.com/FungYang

---

## Related Project

### ElsOverlay

Main project:

https://github.com/FungYang/ElsOverlay

ElsBuffRemapping is designed to be used together with ElsOverlay.