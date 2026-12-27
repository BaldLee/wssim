# Wssim

A simple library for simulating Weiß Schwarz finishers. This repo is still under development, and there is no documentation available at this time. If you want to try this project, please refer to `example/simple_sim.cc` for guidance.

## Quick Start

1. Create a new test case function in `example/simple_sim.cc`.
2. Update the main function to call the new function. (The `wssim::benchmark` function may be helpful.)
3. Build the code and run it. You will get an `output.json` file including the results.

``` shell
$ mkdir build && cd build
$ cmake ..
$ make -j
$ ./example/simple_sim
```

4. If you want to plot the results, use the script `python/plot_output.py`. (Make sure you have installed matplotlib and numpy.)

``` shell
$ # pip install matplotlib numpy
$ python ../python/plot_output.py -f ./output.json -t "The title" #in build dir
```

## HTML Visualization

`visualize.html` is a self-contained interactive page that reads a benchmark JSON file (default `./output.json`) and shows the kill-probability curves with a crosshair tooltip, legend toggles, keyboard navigation, a table view and light/dark themes.

``` shell
$ # from the repository root, output.json is written to ./output.json
$ ./build/example/simple_sim
$ python3 -m http.server 8000
$ # open http://localhost:8000/visualize.html
```

You can also enter another path on the page, pass one with `?file=...` (for example `visualize.html?file=build/output.json`), choose a local JSON file, or drag and drop it onto the page.

## Third party library
- [nlohmann/json](https://github.com/nlohmann/json)
- [bshoshany/thread-pool](https://github.com/bshoshany/thread-pool)
