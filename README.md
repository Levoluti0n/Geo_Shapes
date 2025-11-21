# GShapes - Geometric Command Drawer

A Qt-based GUI application for drawing geometric shapes using command-line inputs. Built with C++20 and Qt5, following modern OOP principles and design patterns.

## Features

### Core Components
- **Canvas**: Interactive display area where geometric shapes are rendered
- **Command Console**: Input interface for executing shape creation commands
- **Log Window**: Real-time feedback panel showing command execution results

### Supported Commands

#### Shape Creation
- **Line**: `create_line -name {name} -coord_1 {x,y} -coord_2 {x,y}`
- **Triangle**: `create_triangle -name {name} -coord_1 {x,y} -coord_2 {x,y} -coord_3 {x,y}`
- **Rectangle** (diagonal): `create_rectangle -name {name} -coord_1 {x,y} -coord_2 {x,y}`
- **Rectangle** (4 corners): `create_rectangle -name {name} -coord_1 {x,y} -coord_2 {x,y} -coord_3 {x,y} -coord_4 {x,y}`
- **Square** (diagonal): `create_square -name {name} -coord_1 {x,y} -coord_2 {x,y}`
- **Square** (4 corners): `create_square -name {name} -coord_1 {x,y} -coord_2 {x,y} -coord_3 {x,y} -coord_4 {x,y}`

#### Additional Features
- **Connect Shapes**: `connect -object_name_1 {name1} -object_name_2 {name2}` - Connects centers of two shapes with a dashed line
- **Batch Execution**: `execute_file -file_path {path/to/script.txt}` - Executes multiple commands from a file

## Building the Project

### Prerequisites
- CMake 3.22 or higher
- C++20 compatible compiler (GCC 11+, Clang 12+, MSVC 2019+)
- Qt5.15 or higher (Widgets module)
- GoogleTest 1.14+ (automatically fetched for tests)

### Build Instructions

#### Linux/macOS
```bash
mkdir build && cd build
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt/5.15.x/gcc_64 ..
cmake --build .
```

#### Windows
```cmd
mkdir build && cd build
cmake -DCMAKE_PREFIX_PATH=C:\Qt\5.15.x\msvc2019_64 ..
cmake --build . --config Release
```

### Running the Application
```bash
cd build
./GShapes
```

## Usage Examples

### Creating Shapes
```
create_line -name L1 -coord_1 {0,0} -coord_2 {10,10}
create_triangle -name T1 -coord_1 {0,0} -coord_2 {5,0} -coord_3 {2.5,5}
create_rectangle -name R1 -coord_1 {0,0} -coord_2 {5,3}
create_square -name S1 -coord_1 {0,0} -coord_2 {3,3}
```

### Connecting Shapes
```
connect -object_name_1 R1 -object_name_2 T1
```

### Batch Execution
Create a file `examples/test_script.txt`:
```
create_rectangle -name Rect1 -coord_1 {5,5} -coord_2 {13,7.5}
create_triangle -name Triangle_1 -coord_1 {12,25} -coord_2 {25,25} -coord_3 {18.5,16}
connect -object_name_1 Rect1 -object_name_2 Triangle_1
```

Then execute:
```
execute_file -file_path {examples/test_script.txt}
```

## Architecture

### Project Structure
```
GShapes/
├── cmake/              # CMake helper modules
├── include/            # Public API headers
│   ├── core/           # Domain logic interfaces
│   ├── common/         # Cross-cutting utilities
│   └── io/             # I/O adapters
├── src/
│   ├── core/           # Domain logic implementation
│   ├── ui/             # Qt UI components
│   ├── io/             # File I/O implementation
│   └── main.cpp        # Application entry point
├── resources/          # Qt resources (icons, etc.)
├── examples/           # Example command scripts
```

### Design Patterns

1. **Command Pattern**: All operations are encapsulated as command objects
   - `Command` interface with `execute()` method
   - Concrete commands: `CreateLineCommand`, `ConnectCommand`, etc.
   - Enables undo/redo (future) and batch execution

2. **Factory Pattern**: `CommandParser` creates command objects from strings
   - Decouples parsing from execution
   - Easy to extend with new commands

3. **Repository Pattern**: `ShapeRepository` manages shape storage
   - Encapsulates data access
   - Enables future persistence layer

4. **Strategy Pattern**: `ILogSink` for pluggable logging
   - Core logic independent of Qt
   - Testable with mock loggers

5. **Dependency Injection**: `CommandContext` injects dependencies
   - Commands are testable
   - Dependencies are explicit

### Object-Oriented Design

- **Inheritance**: Shape hierarchy (`ShapeModel` → `PolylineShapeModel` → concrete shapes)
- **Encapsulation**: Private data, public interfaces throughout
- **Polymorphism**: Virtual methods for rendering and execution
- **Code Reuse**: Shared `PolylineShapeModel` base class

## Technical Details

### Coordinate System
- World coordinates: User-provided coordinates (can be negative)
- Screen coordinates: Automatically scaled to fit viewport
- Y-axis: Flipped (world Y increases upward, screen Y increases downward)
- Viewport: Automatically calculates bounds and scaling

### Rendering
- Shapes rendered using `QPainter` with antialiasing
- Lines: Blue, 2px width
- Polygons (triangles, rectangles, squares): Blue fill with semi-transparent overlay
- Connections: Black dashed lines
- Shape names displayed as labels near shape centers