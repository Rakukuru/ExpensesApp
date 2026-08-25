# ExpensesApp

A C++ console application for storing, reading and categorizing expenses on a monthly basis

## Description

This application has been created for personal use and also as a way to get some in-depth learning of the C++ language. Project starts with the C++14 language, and future C++17 and C++20 versions wil be released, further improving and optimizing the code.

## Example outputs

* The generated csv files will look like this:
```
AMOUNT (cents); DESCRIPTION; TYPES; TIMESTAMP
220;Patreon;Subscription,Entertainment;14/08/2026 - 16:30
2260;Uber to Cork Airport;Travel;14/08/2026 - 16:30
4100;Coursera;Subscription;14/08/2026 - 16:31
```
* And when reading the expenses from the command line they will look like this:
```
>> read

Reading expenses from 8/2026:
AMOUNT(eur)    TYPES                         DATETIME                 DESCRIPTION
------------------------------------------------------------------------------------------------------------------------
2.20           Subscription,Entertainment    14/08/2026 - 17:30       Patreon
22.60          Travel                        14/08/2026 - 17:30       Uber to Cork Airport
41.00          Subscription                  14/08/2026 - 17:31       Coursera
```

## Getting Started

### Dependencies

* Visual Studio 2022 Community
** Desktop development with C++
* Visual Studio Code
** Prettier
** CMake Tools
* Windows

### Installing

* Compile the code using MSCV's cl.exe (x86). .vscode/tasks.json already will ask to try and find cl.exe on your path. 
* launch.json  defines a DEBUG configuration for Visual Studio Code

### Executing program

* How to run the program
```
cl.exe ExpensesApp.exe
```

### Testing

* To run the tests, you will need CMAKE since we use GoogleTest. Make sure you have cmake installed somewhere in your pc.
* For Visual Studio Code, install the ms-vscode.cmake-tools extension and configure it with your compiler (cl.exe x86).
* List of commands for building the tests with CMake:
```
> cmake -S . -B build --> Configure cmake using CMakeLists.txt. -S: source dir , -B: build dir

> cmake --build build --> Compiles the code from the --build "build" folder

> ctest --test-dir build --> Execute the testing
```

## Help

A list of available commands can be seen when running the following command inside the application
```
help
```
Feel free to send me a DM through telegram at: https://t.me/DancingDogRaku

## Authors

Raúl Sanchez Monera
[@Rakukuru](https://github.com/Rakukuru)
[LinkedIn](https://www.linkedin.com/in/raul-sanchez-monera/)

## Version History

* cpp14
    * Initial Release