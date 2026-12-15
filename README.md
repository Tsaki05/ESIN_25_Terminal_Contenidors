# Container Terminal Manager (C++)

Simulation of a port container terminal, written in C++17 for the **Data Structures (ESIN)** course at the Universitat Politècnica de Catalunya (UPC), 2025.

The terminal stores containers of length 10, 20 or 30 in a 3D yard (rows × slots × floors). Containers that cannot be placed go to a waiting area, and the program tracks every crane operation and the yard's fragmentation.

## What it does

- **Insert and remove containers** by licence plate, with automatic relocation of the containers stacked on top of the one being removed.
- **Two placement strategies:**
  - `FIRST_FIT`: scans the yard for the first free gap that fits.
  - `LLIURE` (free list): keeps an ordered list of free gaps, so each insertion avoids a full scan of the yard.
- **Waiting area:** containers without space wait there and are placed automatically when space is freed.
- **Metrics:** number of crane operations and yard fragmentation.
- **Queries:** location of a container, container occupying a given position, contents of the waiting area.

## Design

| Module | Files | Implementation |
|---|---|---|
| `ubicacio` | `ubicacio.hpp/.cpp/.rep` | Position in the yard (row, slot, floor) |
| `contenidor` | `contenidor.hpp/.cpp/.rep` | Container: plate and length, with validation |
| `cataleg<Valor>` | `cataleg.hpp`, `cataleg.t`, `cataleg.rep` | Generic catalog: **hash table with separate chaining**, custom hash function |
| `terminal` | `terminal.hpp/.cpp/.rep` | Yard, waiting area, placement strategies and crane logic |

Every operation is documented in the source with its precondition, postcondition and asymptotic cost.

## Build and run

The project depends on `libesin`, the course's support library (error handling and the test driver). It is not included in this repository.

```bash
make            # builds ./gestterm with the test driver (driver_gestterm.cpp)
make mytest     # builds with main.cpp, an interactive visualisation of the yard
make clean
```

Run the public test suites:

```bash
./gestterm < jp_public_terminal.in > jp_public_terminal.res
diff jp_public_terminal.out jp_public_terminal.res
```

| Test suite | Covers |
|---|---|
| `jp_public_contenidor` | Container validation |
| `jp_public_ubicacio` | Positions |
| `jp_public_cataleg` | Hash-table catalog |
| `jp_public_terminal` | Terminal operations and strategies |
| `jp_public` | All of the above combined |

`gestterm.err` holds the error messages used by the driver.

## Tech

C++17 · g++ · Make · templates · manual memory management (rule of three) · hash tables
