# 🌅 Final CS103 Project
## project structure
- Usage of `Raylib` Library
- `devcontainer`: some setup for running this project in VSCode/Github Codespaces
- `CMakeLists.txt`: a configuration file that will make compiling this project a lot simpler, as we will include multiple files + libraries

### to run the example, example.cpp
1. Read through `example.cpp` first. What will this file do? How does it do it? Look in the comments for links to the `raylib` documentation.
2. Find the green "Use this template" button - click that and choose "Create a new repository". This will be your own copy of this code.
3. In your new copy, click the green "Code" button and choose "Create codespace on main". This will open an IDE for you, a place to edit and run c++
4. This may take a few minutes to load initially! ⏰ ...
5. Find your files on the left, and your terminal at the bottom. When you are ready for the terminal, type the following and press enter:
 ```
  cmake -B build
```
This uses a tool called `cmake` which reads the `CMakeLists.txt` file and starts the compiling and build process in a folder called `build`. Next, type and press enter:
```
cmake --build build
```
This command completes the compiling process in the `build` folder, and adds your executable program (like `a.out`) to that folder. This replaces typing `g++`
Once that compiling is all finished, in the terminal type and press enter:
```
./build/example
```
This is just like when I type `./a.out` in class - except now we have a program called `example` that's in the `build` folder. Pressing enter here will start that program.

# EXTRA NOTES
If doesn't work, (wasn't working because of .jpg convert, so force it)
- For Windows (was tested on Zed)
```
Remove-Item -Recurse -Force build
cmake -S . -B build -G "MinGW Makefiles" -DCUSTOMIZE_BUILD=ON -DSUPPORT_FILEFORMAT_JPG=ON
cmake --build build
```
- For Linux
```
rm -rf build
cmake -S . -B build -DCUSTOMIZE_BUILD=ON -DSUPPORT_FILEFORMAT_JPG=ON
cmake --build build
```
Found solution via claude.ai when getting compilation time errors (major issue started w/ being unable to recognize the image type). The windows solution was later copy-and-pasted back into Claude.ai to find the solution for the Linux Distro which was also giving the same error.

Dependencies needed are raylib, and cmake library
```https://www.raylib.com/```
```https://cmake.org/download/```
