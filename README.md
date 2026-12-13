# Minecraft-ModM

A CLI tool for managing Minecraft mods/plugins for servers. Supports both Modrinth and CurseForge mods.

## About

This project targets server owners, because it might be hard to install mods/plugins in a CLI server interface. I had that problem, and I hated when I had to update my server. So, this is the solution.

## Dependencies

- [libcurl](https://curl.se/libcurl/) (for downloading mods/plugins)
- A C++ compiler with C++20 support (e.g., `g++`)
- `make` utility
- nlohmann/json library

## Binary name

This project's binary is called

```bash
mcmodm
```

## Installation

In order to install this program, you should download a file from `releases` section.
Then, you have to install the program. Installation is different for both Windows and Linux users.

### Windows

1. Download .zip (not the 'Source code' one) from <a href="https://midnightpavlaka635920.itch.io/minecraft-modm">Here</a>.
2. Copy it into your home directory, it should work.
3. Run `cmd.exe` (`Win+R`, type `cmd`, press `Enter`), or easier, open terminal from the folder where `mcmodm.exe` is stored. If you do so, skip step 4.
4. `cd` into folder where you extracted zip, the folder is called `wb`.
5. Double-click `mcmodm.exe` in File Explorer, or run `mcmodm.exe` in Command Prompt with no arguments. This starts the interactive `mcmodm` shell inside a Command Prompt window (the prompt changes to `mcmodm>`). You can instead run `.\mcmodm.exe <options>` to execute a command directly.
6. You should download CA certificate from <a href='https://curl.se/docs/caextract.html'>here</a> and copy it into the same folder as `mcmodm.exe` if it doesn't work, but now it is included in `.zip`.<br>**Note** that you will have to rename file to `cacert.pem`.

### Linux (Debian/other)
This does not involve any action beforehand.
1. Copy the contents of `build-linux.sh` into a file on disk called e.g. `build-linux.sh`.
2. Make that file executable by running `chmod +x build-linux.sh`.
3. Run that fule with `./build-linux`.
4. Follow installer guides.
5. Instalation complete, a new folder `Minecraft-ModM` appears. You can use that to update.

### Arch Linux

I've made AUR package called `mcmodm`. Use your favorite AUR helper to install it. Example:

```bash
yay -S mcmodm
```

## Setting up

1. Navigate to the directory where you extracted the zip. On Windows, you can double-click `mcmodm.exe` to open the interactive `mcmodm` shell in a Command Prompt window, then enter commands without the `mcmodm` prefix. Alternatively, use a MinGW64 shell where the user home directory is `/C/Users/Username/`.<br>On Linux after `sudo make install`, you can simply run `mcomdm` to get into the shell.
2. To create a version file, run
   ```bash
   mcmodm setup <path> <version> <loader> (loader)
   ```
   - `req.json` should be in the same folder where mods/plugins will be installed to, **if you disabled automatic path handling during setup. Otherwise (default), it should be minecraft folder**
   - Multiple loaders can be set by listing them after `<version>`.
3. (Optional) Set a default path by creating a config file when running `mcmodm setup ..`. You should press `y` when the setup asks you to, and it will be done.<br>You could add an instance too. Look the `Managing Instances` section.
4. (**For clients ONLY**) When prompted for automatic path management, say **y**(yes). If it is an server, say **n**(no)!
5. If you are going to use CurseForge mods, follow steps from **CurseForge API** section.
6. You are ready

## Managing instances
Instances are added in v2.0
You can save named installation targets and reuse them across commands.
For example, adding, listing, and removing instances:
```bash
mcmodm instance add prod /srv/minecraft/plugins
mcmodm instance add client ~/.minecraft/mods
mcmodm instance ls
mcmodm instance rm prod
```

Once an instance exists, you can reference it with `-i` instead of typing the path manually:

```bash
mcmodm list -i prod
mcmodm install sodium -i prod
mcmodm remove sodium -i prod
```

You can also bypass the default path or instance completely by passing `-p <path>`:

```bash
mcmodm list -p /srv/minecraft/plugins
mcmodm install sodium -p /srv/minecraft/plugins
```

`-p` and `-i` are supported by most commands and cannot be combined together.<br>For `setup` and instance managing, `-i/-p` is disabled!

## Shell usage

You can use `mcmodm` either as a normal CLI program or as an interactive shell.

### Interactive shell

Run the program with no arguments to start the built-in shell:

```bash
user@machine:~$ mcmodm
mcmodm> help
mcmodm> list -i prod
mcmodm> install sodium -p /srv/minecraft/plugins
mcmodm> exit
```

Inside the shell, you type commands without the `mcmodm` prefix. The shell accepts the same commands as the normal CLI, and it supports:

- `help` to print the command list
- `exit` to quit. Ctrl+D also exits.

### Direct shell usage

You can also run the tool directly from your shell in the usual way:

```bash
mcmodm list -i prod
mcmodm install sodium -p /srv/minecraft/plugins
mcmodm verify_installed -i my_server
mcmodm instance add prod /srv/minecraft/plugins
```

This works in bash, zsh, and other Unix-like shells, and also in Windows shells when the binary is on your `PATH`.

## Usage

Commands:  
**When you have multiple words in some text, put that text in quotes.**

### Global selectors

- `-p <path>`: Use a specific install directory for this command.
- `-i <instance_name>`: Use a saved instance for this command.
- You can use either option in most commands; they are mutually exclusive.
- If neither is provided, the tool will use the configured default path or instance if available.

### Commands

- Search for mod/plugins:  
  `mcmodm search <mod/plugin name>`
- Install mod/plugin(s):  
  `mcmodm install <Project ID>... [options] [Install Path]`  
  Dependencies will be installed. Multiple packages can be installed. Path is optional if default is set.
  #### Options:
    - `--override-version=1.21.8` and `--override-loader=fabric`. They are used when you want to download **plugins** for version other than configured one.
    - `--vn=mc26.2-0.9.2-alpha.4-fabric`. It installs the specified project by version numbers, also doesn't use setup config. In all of those options the value is typed after `=`.
    - `--noverify` Disables integrity check.
- Remove mod/plugin(s):  
  `mcmodm remove <Project ID>... [Install Path]`  
  Multiple packages can be removed. Path is optional if default is set.
- List installed plugins:  
  `mcmodm list [Install path]`  
  Path is optional if default is set.
- Update all packages:  
  `mcmodm updateall <new Game version> [Install path]`  
  Path is optional if default is set.
  #### Options:
    - `-f` of `--force`. Skips un-upgradeable packages
    - `--noverify`. Skips integrity check.
- Install packages easily (follow instructions that appear):  
  `mcmodm easy_install [path]`  
  Path is optional if default is set.
- Remove packages easily (follow instructions that appear):  
  `mcmodm easy_remove [path]`  
  Path is optional if default is set.
- Install all packages from a file:  
  `mcmodm iff <path_to/packages.json> <install-path>`  
  There, `path_to/packages.json` should point to a file.
  #### Options:
    - `--noverify`. Skips integrity check.
- Check if all installed packages are available for updating to a specific version and loader:  
  `mcmodm ck_upd <update_version> <loader> [installation_folder]`  
  Path is optional if default is set.
- Install a local .jar file:  
  `mcmodm il <file_to_install> <name> <loader> [path_to_install]`  
  Path is optional if default is set.
- List compatible versions for a project with a specifiable loader:  
  `mcmodm listver <project_id> (loader)`
- Show detailed info for a project:  
  `mcmodm info <project_id>`
- List compatible loaders for specific version of the project:
  `mcmodm lscompl <version> <project_id>`
  
  Example:`mcmodm lscompl 26.3 cf:394468`
- Print information about setup:
  `mcmodm setupinfo [path]`
- Verify installed mods still exist on disk:
  `mcmodm verify_installed [path]`
  - Checks each installed package against the actual files in the target folder.
  - If something is missing, it asks whether to reinstall, uninstall, or do nothing.
  - The older alias `mcmodm verify-installed` is still accepted for compatibility.
  - Path is optional if default is set.
- List version numbers:
  `mcmodm listvernums <project_id> [game_version]`
- List dependencies for a project in the configured installation:
  `mcmodm get-deps <project_id> [-p <path> | -i <instance_name>]`
- Manage saved instances:
  `mcmodm instance add <instance_name> <instance_path>`
  `mcmodm instance rm <instance_name>`
  `mcmodm instance ls`
- Manage the saved CurseForge API key:
  `mcmodm apikey set` prompts for a key and saves it.
  `mcmodm apikey remove` deletes the saved key.
**IMPORTANT** By `[path]`, I also mean -i/-p. Those two override default path. Also, -i/-p isn't supported for `setup` and all `instance` commands
## CurseForge support

`mcmodm` also supports CurseForge mods and plugins.

To use it, save your CurseForge API key with `mcmodm apikey set`. The key is stored in the application configuration directory. Remove it with `mcmodm apikey remove`. <br>Public API may be added later(this was written on 27/11/2026).

Then use the project ID prefixed with `cf:`:

```bash
mcmodm search sodium
mcmodm install cf:1234567 -p /srv/minecraft/plugins
mcmodm info cf:1234567
mcmodm listver cf:1234567
```

The `cf:` prefix tells `mcmodm` to query CurseForge instead of Modrinth. This works for searching, install, info, and version listing where the API is available.
## Compiling yourself

### App
There is a Makefile. Use `make -j$(nproc)` to compile on Linux/macOS, `sudo make install` to install system-wide. Source files are in `src/` and header files are in `include/`.  
On Windows, steps are similar after installing dependencies, using a MINGW64 shell. You should run `make win -j$(nproc)` in order to make a binary that is somewhat portable. Also, you should run `copyreq.sh` from a subfolder of `Minecraft-ModM` (copy `mcmodm.exe` first) in order to make that binary work outside of MinGW, and also download `cacert.pem` and place it next to the binary.

### Shared library
**NOTE:** The shared library can be built only on Linux so far.
You should run `make shared` to make the shared object file, and then `sudo make install-shared` to install that shared object and headers to system PATH.


## Notes

- In commands above, `Install path` or `Path to req.json` is a directory and thus shouldn't contain `req.json`.
- Paths in brackets `[path]` are optional if a default path is configured.
- (OPTIONAL, BUT USEFUL) Add folder where `mcmodm.exe` is located to the PATH, there are online tutorials for that. If you do that, you can run the program from any place on disk inside of CMD/Powershell.
- Modrinth API works with both slugs and project IDs, but this tool uses project IDs since they are more reliable, don’t change, and you can't run `mcmodm install sodium [path]`. I tried, it failed
- For Resource packs or datapacks, the loader is called `minecraft`!
- For shaders, loaders are called `iris` and `optifine`.
- **When installing CurseForge mods, there for their IDs, there should be `cf:` begining. If it isn't there, add it.**
## How to use this program?

- Open the shell
- On Windows, cd into the directory where the `mcmodm.exe` is. _It is recommended to install it into your home folder._<br>
  Or open the .exe from the File explorer (starts a mcmodm shell).
- Run desired command.

## Examples

Let's say that I have a minecraft server at `~/.server/`. Plugins are in `plugins/` folder, so this is how you initialize.

```bash
mcmodm setup ~/server/plugins/ 26.1 paper bukkit spigot
```

Then, you can do `easy_install` like this, follow instructions that you get by the program

```bash
mcmodm easy_install
```
## CurseForge API
If you are planning to use CurseForge, you will need a CurseForge API key. Some CurseForge features, including search and `easy_install`, require it.<br>
The key is now supplied w/ project (v3.1+), but you can get one yourself one, a personal api key:
### How to obtain it:
    1. Make an account on CurseForge for studios.
    2. Get yourself a key.
    3. Run `mcmodm apikey set` and enter your **private** key when prompted.
### Notes about it
    - Do not share it with others, please. API is free.
    - If API suddenly stops working (you will see when searching) but it worked before, get yourself a new API key.

## Shared Library

So, if you want to use my shared library with `main.cpp` of this program, you have to make a few changes:
	- change this line `#include "../include/setup.h"` to `#include "pbmcmodm/setup.h"`
	- repeat that for `color.h` and `mcmodm.h`
	- That is it.

## Shell usage

You can use `mcmodm` either as a normal CLI program or as an interactive shell.
