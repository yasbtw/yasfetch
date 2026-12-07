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


# `yasfetch` Template Formatting Guide

`yasfetch` uses a lightweight, zero-allocation template engine to format system information. You can customize your output layout by editing `template.txt` using `%` placeholders.

## Available `%` Placeholders

| Flag | Description | Example Output |
| :--- | :--- | :--- |
| **`%h`** | System hostname (`nodename`) | `cachyos` |
| **`%o`** | Operating system name & architecture | `CachyOS x86_64` |
| **`%k`** | Kernel name & release version | `Linux 6.11.6-arch1-1` |
| **`%s`** | Active user shell | `bash` |
| **`%u`** | System uptime (hours and minutes) | `4h 12m` |
| **`%m`** | Memory usage (`Used / Total` in GiB) | `3.42 GiB / 15.60 GiB` |
| **`%%`** | Literal percent sign | `%` |

*(Note: Any unrecognized `%` sequence—such as `%z`—will print the character following `%` literally.)*

---

### Customization
Edit logo.txt to change the ASCII art displayed by yasfetch.

### Todo
- [x] Custom Logo Support
- [x] Retrieving Info
- [x] Custom Image Support
- [ ] Color customization
- [ ] Args support
- [ ] Configuration file for info
