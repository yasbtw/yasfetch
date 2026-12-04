## ~/ yasfetch
A lightweight system information tool written in C, inspired by Fastfetch.

![example](image.png)

### Features
Displays system information alongside ASCII art.
Customizable ASCII logo through logo.txt.
Lightweight and fast.

### Build
Clone the repository:
```
git clone https://github.com/yasbtw/yasfetch
```
Build it using CMake:
```
cmake -S . -B build
cmake --build build
```
Run
```
./build/yasfetch
```

### Customization
Edit logo.txt to change the ASCII art displayed by yasfetch.

### Todo
- [x] Custom Logo Support
- [x] Retrieving Info
- [x] Custom Image Support
- [ ] Color customization
- [ ] Args support
- [ ] Configuration file for info
