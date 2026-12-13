## ~/ yasfetch
A lightweight system information tool written in C, inspired by Fastfetch.

![example](assets/image.png)


<br>

<img src="assets/toro.png"  align="right" height="270px" width="400px">

yasfetch is a fast command line system information tool written in C. It prints your system details next to custom art without pulling in heavy runtime overhead. It shows information that other people want to see

It comes with a wide range of templates so you don't have to build a layout from scratch just to get something clean. Whether you want a compact two line header, a tight block for screenshots, or a fuller breakdown, you can switch styles quickly instead of rewriting everything by hand. Each template stays easy to tweak too, so starting from one that's close and adjusting labels, order, or spacing takes seconds

<img src="assets/arch.png"  align="right" height="270px" width="400px">


It starts with a default setup you can edit freely instead of locking you into one rigid layout. Swap in custom ASCII art, reorder lines, and pick formats that fit your setup as your rice changes over time. Everything stays lightweight enough to finish in microseconds, even when you tweak spacing, labels, and separators to match the rest of your desktop. You can display an a custom ASCII file or nothing at all whatever fits the look you want without turning a simple fetch into a second project.<br clear="right">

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
yasfetch                      # yasfetch output
yasfetch -a ~/logo.txt        # custom ASCII art file
yasfetch -c ~/template.txt    # use a specific config info file
yasfetch -f ~/config/         # load a specific config directory
yasfetch -h                   # help
```


<details>
<summary><strong>Example <code>template</code></strong></summary>

```bash

%a%n%r@%h
%a⚙︎ Kernel%r: %k
%aλ Wm%r:     %w
%a⏱ Uptime%r: %u
%a≡ Mem%r:    %m

```
</details>


# `yasfetch` Template Formatting Guide

`yasfetch` uses a lightweight, zero-allocation template engine to format system information. You can customize your output layout by editing `template.txt` using `%` placeholders.



## Available `%` Placeholders

| Flag | Description | Example Output |
| :--- | :--- | :--- |
| **`%h`** | System hostname (`nodename`) | `cachyos` |
| **`%k`** | Kernel name & release version | `Linux 6.11.6-arch1-1` |
| **`%w`** | Current Desktop Window Manager | `Hyprland` |
| **`%u`** | System uptime (hours and minutes) | `4h 12m` |
| **`%m`** | Memory usage (`Used / Total` in GiB) | `3.42 GiB / 15.60 GiB` |
| **`%n`** | User name | `yas` |
| **`%a`** | Start color accent | `\033[1;36m (colored text)` |
| **`%r`** | End of color | `\033[0m (default text)` |
| **`%%`** | Literal percent sign | `%` |

*(Note: Any unrecognized `%` sequence—such as `%z`—will print the character following `%` literally.)*

---

## Benchmarks

Benchmarked on **CachyOS (`x86_64`)** my pc ofc using [`hyperfine`](https://github.com) (`--warmup 10 --runs 1000`):

| Metric | Mean ± σ | Min … Max |
| :--- | :--- | :--- |
| **Wall Time** | **280.7 µs** ± 48.4 µs *(~0.28 ms)* | 238.9 µs … 637.2 µs |
| **Memory** | **3.8 MiB** ± 0.1 MiB | 3.5 MiB … 3.9 MiB |

```text
Benchmark 1: yasfetch (1000 runs)
                   mean ±     σ    min …   max
  Wall Time [µs]  280.7 ±  48.4  238.9 … 637.2
  Memory [MiB]      3.8 ±   0.1    3.5 …   3.9
```

### Customization
Edit logo.txt/template.txt to change the ASCII art displayed by yasfetch.

### Todo
- [x] Customizable Logo/Sysinfo configuration file
- [x] More retrievied system info
- [x] Custom Logo Support
- [x] Color customization
- [x] Args support
- [x] Logo automatic padding width
- [ ] Custom Image Support
- [ ] Padding left option
- [x] Color reset per line
- [x] Hardware specifications
- [x] More configs
- [ ] Add a third config file for global vars
- [ ] Auto unit conversion basically if unit is under 1gb it becomes automatically mb
- [ ] Auto os recognizer