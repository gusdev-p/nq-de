# NQ-WM

This branch was created to fit the `NQ-WM`, that is the Window Manager, I like to say that is the most important part of a DE.

## How to build and test it?

The project basically uses CMake + GNU Make, so you can use the CMake pure path or use the makefile wrapper I created.

### Dependencies

#### Debian/Ubuntu and distros based on it

This command installs all basic dependecies to compile the project. Note that to try you will execute it directly or use `Xephyr`.

```sh
sudo apt update && sudo apt install build-essential cmake ninja-build libx11-dev
```

If you want Xephyr too just use:

```sh
sudo apt update && sudo apt install xserver-xephyr
```

### Cmake Path

To compile the `NQ-WM` with only CMake you will need some dependecies first.

After installing the depdencies, we will create the CMake build directory! First, to avoid old builds, we will remove the `build` directory with:

```sh
rm -rf build
```

With no chances to have old builds, we will create the Cmake directory with:

```sh
cmake -B build -G Ninja
```

Now, the last but most important, COMPILE!

```sh
cmake --build build
```

If you don't get any errors until here, congratulations! you compiled `NQ-WM` successfully! The result would be in `build/nq-wm`.

### Make wrapper path

To compile `NQ-WM` with the make wrapper path is the most simple way! just use

```sh
make
# or
make all
```

And with that NQ-WM is compiled! obviously if you don't get any error.

#### Testing NQ-WM with make wrapper

When the NQ-WM was successfully compiled, you can test it with the makefile again! just using:

```sh
make test
```

It will get the `DISPLAY` variable in the [config.mk](./config.mk) this file is responsible to contain miscellaneous values.

Note: this test awaits that the `DISPLAY` value is a valid display to use, you can try it with the Xephyr.

### Xephyr Utilization

To use the Xephyr there is not much mystery. Just install it and run this command in your terminal:

```sh
Xephyr -screen 1280x800 :3 &
```

If you don't want this specific resolution you can change it, don't worry ;)

Note that in this example I'm using the `DISPLAY` as `:3` you can change it too.