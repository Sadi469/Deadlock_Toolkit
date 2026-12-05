# Deadlock Detectives — Deadlock Toolkit
Tuhin on the go

An educational Operating Systems Lab project demonstrating resource allocation, Banker's safety algorithm, resource-request handling, deadlock detection, and a browser-based visual simulator.

## Modes
- **Terminal mode:** C11 implementation compiled with GCC.
- **Browser simulator:** HTML/CSS/JavaScript interface with interactive matrices and algorithm demonstrations. The browser simulator currently runs its demonstration logic in JavaScript; it is not an HTTP client for the C executable. The C implementation remains the authoritative terminal implementation.

## Requirements
- GCC supporting C11
- GNU Make
- Bash (for the simple test script)
- Modern web browser

## Build and run (Linux / WSL2)
```bash
sudo apt update
sudo apt install build-essential
make
./build/deadlock-detectives
```

Load a sample scenario:
```bash
./build/deadlock-detectives examples/safe.txt
./build/deadlock-detectives examples/deadlock.txt
```

The program asks for a menu choice after loading the data:
1. Banker's safety check
2. Deadlock detection
3. Resource request
4. Exit

## Run the browser simulator
Open `web/index.html` in a modern browser, or serve the folder:
```bash
cd web
python3 -m http.server 8000
```
Then visit `http://localhost:8000`.

## Input file format
First line: `<process_count> <resource_count>`
Then Allocation matrix (one row per process), Maximum matrix (one row per process), Available vector, and current Request matrix (one row per process).

## Limits
The C terminal implementation supports up to 10 processes and 10 resource types. The web demo supports up to 8 processes and 6 resource types.

## Important academic note
This is an educational simulator, not a production operating-system resource manager. The included deadlock detection method uses the standard multiple-instance detection pattern with the remaining claim represented by Need; use scenarios consistent with the model when interpreting results. Wait-for graph and cost-based recovery can be added as extensions if required by the instructor's final rubric.

## Suggested demonstration
1. Load `examples/safe.txt`, choose Banker's safety.
2. Load `examples/deadlock.txt`, choose deadlock detection.
3. Enter a resource request and observe grant/wait/deny and rollback behavior.
4. Open the browser simulator and load the same named examples.

## Repository contents
- `src/`: modular C source and header
- `web/`: dashboard frontend
- `examples/`: sample input files
- `tests/`: basic build check
- `docs/`: project notes

## AI assistance disclosure
Review and understand all code before submission. Record any AI-assisted changes and verify each algorithm with instructor-approved test cases.
