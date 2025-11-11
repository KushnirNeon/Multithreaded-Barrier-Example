# Multithreaded Barrier Example

This C++ program demonstrates the use of `std::barrier` and `std::jthread` to coordinate multiple threads performing actions in synchronized steps. Each thread executes a series of actions and waits at a barrier until all threads reach the same step before proceeding.

---

## Features

- Uses `std::jthread` for automatic thread management  
- Uses `std::barrier` to synchronize threads at each step  
- Writes thread-safe output to `output.txt` using `osyncstream`  
- Handles variable numbers of steps and actions for each thread  

---

## Requirements

- C++20 or higher (for `std::jthread`, `std::barrier`, and `osyncstream`)  
- Standard C++ compiler (e.g., `g++`)  
