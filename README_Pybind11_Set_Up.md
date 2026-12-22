# README #

## Setting Up pybind11 ##

### 1. Update your repo (git pull) (make sure your target is main) ###

### 2. Initialize the submodule ###
`git submodule update --init --recursive`

### 3. Build with CMake\ ###
**\*Make sure your venv is active**
```
cmake -S . -B build
cmake --build build
```

* **If CMake picks your system Python instead of your venv Python then delete build, and try these:**
```
cmake -S . -B build -DPython\_EXECUTABLE="$(python -c 'import sys; print(sys.executable)')" cmake --build build
```

### 4. Verify ###
From the repo root run:
```
pytest -v
```
* **Because of the pyproject.toml this command should not run any tests in /extern**

