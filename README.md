<p align="center">
  <img alt="AeroMC Logo" src="program_info/org.prismlauncher.PrismLauncher.svg" width="128" height="128">
</p>

<h1 align="center">AeroMC</h1>

<p align="center">
  <b>A customizable Minecraft launcher focused on style, personalization, and high FPS.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-Windows_%7C_Linux-38bdf8?style=for-the-badge" alt="Platform">
  <img src="https://img.shields.io/badge/Qt-6-22c55e?style=for-the-badge" alt="Qt 6">
  <img src="https://img.shields.io/badge/License-GPLv3-0f172a?style=for-the-badge" alt="License">
</p>


> **Disclaimer:** **AeroMC** is an unofficial custom fork of [Prism Launcher](https://prismlauncher.org). It is not affiliated with, endorsed by, or connected to the Prism Launcher or MultiMC projects. All original trademarks and assets belong to their respective owners.

---

### Key Features

**5 Built-in Custom Themes:** *AeroMC Dark* (default), *Emerald*, *Amethyst*, *Crimson*, and sleek *OLED* - modern dark UI with smooth rounded corners.
* **Full Main Menu Personalization:** Set any custom background image (`.png`, `.jpg`, `.webp`, `.gif`) with adjustable opacity, featuring the animated **Maxwell** cat and a festive **Snowfall Effect**.
  **Built-in Discord Rich Presence:** Displays your active status on Discord with the AeroMC logo, active instance name, Minecraft version, and session timer.
* **Flexible Accounts & Ely.by:** Create local offline profiles without requiring a Microsoft account, plus native **Ely.by** authentication with automatic `authlib-injector` setup.
* **Persistent Per-Version Playtime:** Tracks total hours and minutes played per Minecraft version (`View → Version Statistics`), keeping your stats even if instances are deleted.

---

### Screenshots

<p align="center">
  <img src="docs/screenshot_clean.png" alt="AeroMC main window with a custom background" width="49%">
  <img src="docs/screenshot_maxwell.png" alt="AeroMC main window with the animated Maxwell cat" width="49%">
</p>

---

### Download & Run (Windows)

1. Go to the [**Actions**](../../actions) tab (or the [**Releases**](../../releases) section).
2. Open the latest successful **Build** workflow run with a green checkmark.
3. Scroll down to the **Artifacts** section and download **`PrismLauncher-Windows-MSVC-Portable-...-Release.zip`**.
4. Extract the archive to any folder and launch **`AeroMC.exe`**.

---

### Building from Source

AeroMC is built using **CMake** and **Qt 6** on top of the open-source Prism Launcher codebase.

---

### Security Note

**Offline accounts are not authenticated.** The launcher only creates a local profile - no password or token is ever verified, so anyone using the same username can play *as you* on any server. Use them for single-player and trusted LAN games only; on public servers, sign in with a **Microsoft** or **Ely.by** account, where your identity is actually checked.

## License

All launcher source code is licensed under the **GPL-3.0-only** license. Original Prism Launcher branding assets are licensed under **CC BY-SA 4.0**.

