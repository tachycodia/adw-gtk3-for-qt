# adw-gtk3-for-qt

A native theme for Qt 5 and Qt 6 Widgets that brings the look of [adw-gtk3](https://github.com/lassekongo83/adw-gtk3) to Linux Qt apps. Pick it from the same **Style** menu as Fusion or Adwaita. It uses your Qt colours by default and can follow Noctalia automatically.

## Why I built it

I wanted the GTK and Qt apps on my Noctalia desktop to look like they belonged together. I followed [Noctalia’s GTK setup guide](https://docs.noctalia.dev/noctalia/templates/official/gtk-qt/#gtk-34-applications) and chose adw-gtk3 for my GTK apps. Matching the colours helped, but I could still tell which toolkit I was using every time I opened a dropdown or adjusted a slider.

I wanted a style I could select in Qt6ct that would bring those controls closer to adw-gtk3 and follow my Noctalia palette as it changed. I built this one with the help of Codex. [See how it compares with other projects](#how-it-compares).

> [!WARNING]
> **AI-generated code.** I don’t have a programming background. I wanted a more cohesive desktop, so I used [OpenAI Codex](https://openai.com/codex/) to write and test this theme. Bugs may appear on other setups. Please review the code and build instructions before installing.

## Screenshots

Qt6ct’s **Appearance** tab and **Toolbar button style** dropdown, shown with two different palettes.

| Default Qt colours | Noctalia KColorScheme |
| --- | --- |
| ![Qt6ct Appearance with the default light palette](screenshots/qt6ct-default.png) | ![Qt6ct Appearance with a dark Noctalia palette](screenshots/qt6ct-noctalia.png) |
| ![Open toolbar dropdown with the default palette](screenshots/qt6ct-default-menu.png) | ![Open toolbar dropdown with Noctalia colours](screenshots/qt6ct-noctalia-menu.png) |

## Installation

### Install with pacman on Arch Linux or CachyOS

1. [Download the x86_64 package](https://github.com/tachycodia/adw-gtk3-for-qt/releases/download/v0.1.1/adw-gtk3-for-qt-0.1.1-1-x86_64.pkg.tar.zst). Open a terminal in the folder where you saved it.

   <details>
   <summary>Verify the checksum before installing (optional)</summary>

   Save [SHA256SUMS](https://github.com/tachycodia/adw-gtk3-for-qt/releases/download/v0.1.1/SHA256SUMS) in the same folder and run

   ```sh
   sha256sum --check --ignore-missing SHA256SUMS
   ```

   Look for `OK` next to the `.pkg.tar.zst` filename. If the check fails, stop and download the package again.

   </details>

2. Install the theme for Qt 5 and Qt 6 with pacman.

   ```sh
   sudo pacman -U ./adw-gtk3-for-qt-0.1.1-1-x86_64.pkg.tar.zst
   ```

3. In Qt6ct or Qt5ct, go to **Appearance → Style**, select **adw-gtk3-for-qt** and click **Apply**. On KDE Plasma, use [Application Style](#choose-the-theme). Reopen your apps.

For updates, download the latest package from [Releases](https://github.com/tachycodia/adw-gtk3-for-qt/releases) and use its filename in the pacman command.

### Build from source on Arch Linux or CachyOS

Extract the project ZIP or clone this repository. With `base-devel` installed, run these commands from the project folder as your regular user.

```sh
cd packaging/arch
bash make-source.sh
makepkg -si
```

This builds and tests both Qt versions. Pacman installs the theme without changing your settings.

For other distributions or a build of just one Qt version, see the [build guide](BUILDING.md).

## Choose the theme

- **KDE Plasma** — Open System Settings, search for [Application Style](https://docs.kde.org/stable_kf6/en/plasma-workspace/kcontrol/kcmstyle/index.html) and select **adw-gtk3-for-qt**. You can keep your Plasma colour scheme.
- **Niri, Sway, Hyprland, Umbriel, GNOME and Xfce** — With [Qt6ct or Qt5ct configured](https://docs.noctalia.dev/noctalia/templates/official/gtk-qt/#qt-applications), open **Appearance → Style**, choose **adw-gtk3-for-qt** and click **Apply**.
- **Just one app** — To try it without changing your desktop settings, run `QT_STYLE_OVERRIDE=adw-gtk3-for-qt my-qt-app`, replacing `my-qt-app` with the app’s command.

Reopen your apps. If you previously used a stylesheet to imitate GTK, disable it in **Style Sheets**.

**Do I need both tools?** Qt6ct manages Qt 6 apps and Qt5ct manages Qt 5 apps. If you only use Qt 6 apps, you can skip Qt5ct.

## Optional Noctalia colours

Skip this section to keep using your normal Qt colours.

1. In Noctalia, open **Settings → Templates** and enable **KColorScheme**.
2. In a Qt6ct build with KDE colour support, such as [qt6ct-kde](https://aur.archlinux.org/packages/qt6ct-kde), choose **Appearance → Color scheme → noctalia (KColorScheme)** and click **Apply**.
3. Change your Noctalia palette to try it. To switch back, select **Default** or another colour scheme.

If Qt5ct or Qt6ct doesn’t list KColorScheme, enable Noctalia’s **Qt** template as well and select **noctalia** in the colour menu. On Plasma, choose **noctalia** in System Settings under **Colors**.

See Noctalia’s instructions for [Qt apps and KColorScheme](https://docs.noctalia.dev/noctalia/templates/official/gtk-qt/#qt-applications) or [KDE Plasma](https://docs.noctalia.dev/noctalia/templates/official/gtk-qt/#kde-plasma-kcolorscheme).

## Compatibility

Tested on CachyOS with Niri and Wayland using Qt 6.12.1 and Qt 5.15.19. Other Linux desktops should work but haven’t been tested here.

Apps that draw their own controls, use Qt Quick, bundle a separate Qt installation or run in a sandbox may look different. The window manager still controls effects such as blur and outer window borders.

## Removal

Choose a different style first and close apps using the theme. If you installed it with pacman, run

```sh
sudo pacman -R adw-gtk3-for-qt
```

## How it compares

**adw-gtk3-for-qt** draws controls such as dropdowns, buttons and sliders in the style of adw-gtk3. You can select it directly in Qt5ct or Qt6ct without installing a separate theme engine or applying a stylesheet.

| Project | What it provides | How it handles colours |
| --- | --- | --- |
| **adw-gtk3-for-qt** | Native Qt 5 and Qt 6 Widgets style inspired by adw-gtk3 | Uses your Qt palette by default. When you select [Noctalia’s KColorScheme](#optional-noctalia-colours), it watches `noctalia.colors` for live updates. |
| [adwaita-qt (victorvintorez)](https://github.com/victorvintorez/adwaita-qt) | Native Qt 5 and Qt 6 style inspired by modern libadwaita | Watches GTK 4’s `gtk.css` for custom colours. Its automatic mode follows the desktop’s light, dark and contrast settings. |
| [adwaita-qt (FedoraQt)](https://github.com/FedoraQt/adwaita-qt) | Native Qt 5 and Qt 6 style based on classic Adwaita. The project is archived. | Offers light, dark and two high-contrast variants. |
| [KvLibadwaita](https://github.com/GabePoel/KvLibadwaita) | A libadwaita-inspired theme for the [Kvantum](https://github.com/tsujan/Kvantum) engine | Uses the colours defined by the selected Kvantum theme. |
| [Adwaita Material You](https://github.com/FrancescoCaracciolo/adwaita-material-you) | Generates matching colours for GTK and Qt apps | Builds palettes from a colour or wallpaper and can recolour an installed Kvantum theme. |
| [pywal16-libadwaita](https://github.com/eylles/pywal16-libadwaita) | Provides colour templates for GTK, Qt5ct, Qt6ct and Kvantum | Applies a pywal16 palette through templates for each toolkit. |

## Contributors

- **[tachycodia](https://github.com/tachycodia)** — Project concept, design direction and visual feedback.
- **[OpenAI Codex](https://openai.com/codex/)** — AI-assisted development, implementation, debugging, packaging and automated testing.

## Credits

- [lassekongo83 and adw-gtk3 contributors](https://github.com/lassekongo83/adw-gtk3) for the GTK 3 theme. Its [widget definitions](https://github.com/lassekongo83/adw-gtk3/tree/v6.5/src/sass/widgets) guided the control shapes, spacing and interaction states.
- [GNOME and libadwaita](https://gnome.pages.gitlab.gnome.org/libadwaita/) for the original design behind adw-gtk3.
- [Qt Widgets](https://doc.qt.io/qt-6/qtwidgets-index.html) for the toolkit and the [style plugin system](https://doc.qt.io/qt-6/qstyleplugin.html).
- [Noctalia](https://github.com/noctalia-dev/noctalia) and [KDE KColorScheme](https://invent.kde.org/frameworks/kcolorscheme) for the colour templates and colour scheme format.
- [Qt6ct](https://github.com/trialuser02/qt6ct), [qt6ct-kde](https://aur.archlinux.org/packages/qt6ct-kde) and [Qt5ct](https://sourceforge.net/projects/qt5ct/) for configuring and testing the theme. [nwg-look](https://github.com/nwg-piotr/nwg-look) provided the GTK reference during development.

This is an independent project. The screenshots show Qt6ct with the KDE patches.

## Licence

[GNU Lesser General Public License, version 2.1](LICENSE), matching [adw-gtk3](https://github.com/lassekongo83/adw-gtk3/blob/v6.5/LICENSE).
