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

### Usage
```bash
yasfetch                        # full-screen centered output
yasfetch -a ~/logo.txt       # custom ASCII art file
yasfetch -c ~/template.txt    # use a specific config file
yasfetch --no-config            # ignore config entirely
yasfetch -h                     # help
```


<details>
<summary><strong>Example <code>template</code></strong></summary>

```bash
%ayas%r@%h
%aOS%r:     %o
%aKernel%r: %k
%aShell%r:  %s
%aUptime%r: %u
%aMem%r:    %m
```
</details>


### Customization
Edit logo.txt to change the ASCII art displayed by yasfetch.

### Todo
- [x] Custom Logo Support
- [x] Retrieving Info
- [x] Custom Image Support
- [ ] Color customization
- [ ] Args support
- [ ] Configuration file for info
