# Decompilation of Luxor 1

This project is a work-in-progress decompilation of Luxor 1 based on the latest Steam release of the game.

This project does not redistribute any assets and people wishing to obtain them can purchase a copy of Luxor [here](https://store.steampowered.com/app/15970/Luxor/)

This project utilises [reccmp](https://github.com/isledecomp/reccmp) to check if it matches the original executable.

Unfortunately only building for 32bit windows is supported due to the fact that 100% of the game hasn't been decompiled yet.

## Building
To build please ensure you have Python 3 installed.

To setup Visual C++ 6.0 to build, please download `MSVC60-VC98.zip` from [here](https://archive.org/details/msvc98-build-tools) and place the `VC98` folder into `tools`.

Once Visual C++ 6.0 has been setup run the following in the root directory to build a release build.
```
python build.py -c vs1998 --configuration release build
```
The output from compilation can be found in the `build` folder.

Building with Visual Studio 2022 is supported as it is the only way to debug the executables, however depending on your install path you may have to modify paths in `build.py`.

## Contributing
Contributions are welcome! But please keep to the establish coding formatting and make sure to make a pull request to contribute back to this repo.
And make sure to attribute added functions with their function addresses in the style reccmp accepts.

Please do not create pull requests for "improved" or "fixed" versions, this repository is meant to be accurate to the officially distributed executables.

### Decompilation Information
Function names are providing by the MacOS version of Luxor also available through Steam.

Type information in the C++ headers isn't 1:1, however my local copy of my IDA project does have matching type info, feel free to reach out if you need any info.