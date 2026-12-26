# Building and testing

For the usual Arch or CachyOS installation, start with the [README](README.md).

## Build just one Qt version

Install a C++17 compiler, Make, qmake and the development files for Qt Widgets and Qt Test. Build the version that matches the applications you use.

```sh
sh build.sh 6
```

For Qt 5, use `sh build.sh 5`. If your distribution calls qmake something else, set `QMAKE`, for example `QMAKE=qmake sh build.sh 5`. The script checks the Qt major version and runs the tests before printing the install location.

To preview the Qt 6 build without installing it, try the following from the project directory.

```sh
QT_PLUGIN_PATH="$PWD/build-6/plugins" QT_STYLE_OVERRIDE=adw-gtk3-for-qt qt6ct
```

The install target uses the plugin directory reported by that version of qmake. To inspect the files without changing the system, stage them first.

```sh
make -C build-6 INSTALL_ROOT="$PWD/stage" install
```

Use your distribution’s packaging tools where possible. For a manual system installation, review the destination and run `sudo make -C build-6 install`. Keep the build directory to remove the manual installation with `sudo make -C build-6 uninstall`. For Qt 5 substitute `build-5`. Never overwrite files already owned by a package manager.

## Arch package

The [PKGBUILD](packaging/arch/PKGBUILD) builds both versions with `qt5-base` and `qt6-base`. The [source script](packaging/arch/make-source.sh) creates a reproducible local archive using GNU tar and gzip. If you have an extracted makepkg source package, it already contains that archive. Run `makepkg -si` beside its PKGBUILD.

After editing the source, regenerate the tarball, inspect the result of `makepkg -g` and update the checksum in the recipe. Run `makepkg -C` to build a clean package. If you have limited RAM, reduce the number of parallel jobs in your makepkg configuration.

## Colour selection

- By default the style uses Qt’s active palette.
- With the Qt5ct or Qt6ct platform theme and custom colours enabled, selecting `noctalia.colors` reads that file directly. Selecting `noctalia.conf` also looks for `color-schemes/noctalia.colors` in the XDG data directory, normally `~/.local/share`.
- `ADW_GTK3_QT_SCHEME=system` disables the extra mapping for one process. Set this variable to an absolute path to use a specific KColorScheme file instead.
- The plugin watches the selected file and its directory for updates, including atomic replacement. It reads surfaces and text from Colors:View, accents from Colors:Selection and popup backgrounds from Colors:Tooltip.

The tests run offscreen and check plugin discovery, Qt’s standard palette, opting into and out of Noctalia, live colour changes, popup geometry, keyboard navigation, spin buttons in both layout directions and progress animation.
