# Eido Analyser

![Windows x64](https://img.shields.io/badge/Windows-x64-163343?style=flat-square) [![Latest release](https://img.shields.io/github/v/release/Rinybow/eido-analyser-live?label=Stable&color=18766e&style=flat-square)](https://github.com/Rinybow/eido-analyser-live/releases/latest) [![Windows build](https://github.com/Rinybow/eido-analyser-live/actions/workflows/windows.yml/badge.svg?branch=main)](https://github.com/Rinybow/eido-analyser-live/actions/workflows/windows.yml)　 [English](README.md) · [Français](README.fr.md)

See your **Eidolon timings** as you play Warframe. Follow a single Teralyst or a full night of tricaps, solo or with up to three teammates.

> **Eido Analyser reads Warframe’s `EE.log` in read-only mode to calculate and display hunt timings.** It never writes to the log, modifies game files, accesses game memory or controls your inputs.

**[Download v0.16.1 for Windows x64](downloads/Eido-Analyser-0.16.1-Windows-x64.zip?raw=1)** · [Release notes](CHANGELOG.md) · [Privacy & security](#privacy--security)

![Solo dashboard with Cetus night progress and a Gantulyst overlay showing Water, limb splits, Capshot, Last Limb and Shrine](docs/preview.svg)

*Illustration with sample timings.* Try the overlay before launching Warframe in **Settings → Place on screen**.

## Start a hunt

Extract the ZIP and open `Eido Analyser.exe`. No installation, account or administrator rights required.

| Mode | How to start |
| --- | --- |
| **Solo** | Start hunting. Solo is automatic and your runs stay on your PC. |
| **Host** | Select **Create session → Copy code**. Wait for **Copied!** and share the same code with your squad. |
| **Client** | Select **Join session → Paste code → Confirm**. Local log reading stops and the host’s timings appear. |

**Lost connection?** The client reconnects automatically and requests the recent timings still available from the host.

## Quick guide

<details>
<summary><strong>Position the overlay and read the Cetus clock</strong></summary>

**Settings → Theme** · Choose from 11 palettes. The PNG uses your selected theme. Overlay colors stay independent.

![Illustration of the unified settings page with overlay preview, switches, backups and updates](docs/settings.svg)

1. Open **Settings**, turn off **Lock position**, then select **Place on screen**.
2. Drag the sample overlay, save its position and turn the lock back on.
3. Choose 80%, 100%, 120% or 140% under **Size**. Adjust opacity and toggle **Last Limb**, **Shrine time** or **Dawn timer** independently.

The bar shows how much of the current day or night has elapsed. The countdown shows time remaining. A ~ marks an estimate until the app gets a time reference from the Plains. **Before hunt** shows the timer and connection status between runs. Green means ready, amber means waiting.

</details>

<details>
<summary><strong>Replace or revoke a session code</strong></summary>

- **New code** replaces the invitation without clearing your hunt. Send the new code to everyone who should reconnect.
- **Revoke code** stops sharing and returns you to solo. Viewers keep timings they already received.
- If the relay is unreachable, the old code stops serving data 12.5 seconds after the last upload.

**2/4** means one host and one active viewer. The counter includes connected apps and browser tabs. Older clients without a temporary ID may be missing.

</details>

<details>
<summary><strong>Understand latency and reconnection</strong></summary>

**Relay** shows the request time to the relay, excluding its reported wait. **Host round trip** measures client → relay → host → relay → client, including queueing. It requires v0.14 or later on both PCs and refreshes about every 15 seconds. This is separate from Warframe’s ping.

Retries range from 0.5 to 8 seconds. The host can share up to 16 recent runs within a 50-minute window. Runs outside that window cannot be recovered through the relay.

</details>

<details>
<summary><strong>Review a single run or save a night</strong></summary>

**Statistics → Night summary** shows captures, best times and averages after one tricap, even if you joined mid-night. Teralyst-only runs count separately after leaving the Plains. The app keeps up to 48 attempts in memory.

Use **Settings → Choose folder** to enable optional CSV backups in solo or host mode. Each extraction saves timings in milliseconds. **History** reads up to 200 recent backups. Dates are in UTC. A dash means a value is missing. **Open folder** shows your files. Turning off saving keeps existing backups.

</details>

<details>
<summary><strong>Update Eido Analyser</strong></summary>

Leave the session after your hunt. Click the orange notice and choose **Update now**. Starting with v0.15.2, the app restarts automatically after verification. Earlier versions still require **Restart**.

New installations check on startup. Saved preferences are preserved. Enable **Settings → On startup** to see a small download arrow when an update is available. Downloads require confirmation. Checks use GitHub repository ID `1504973666` without sending your log or session code. If replacement is interrupted, restore the versioned `.bak` file by giving it the original executable’s name.

</details>

<details>
<summary>Build instructions, timing formulas and network details</summary>

### Build

Linux x86-64, GCC, GNU ld with i386pep, Python 3, Node 24 for relay tests only.

```sh
make test build
python3 windows/package.py
```

For identical bytes use the same toolchain (Debian x86-64, GCC 14.2.0-19, GNU ld 2.44, Python 3.12.16). CI compares two builds on its own runner.

Run `node site/server.mjs` for the standalone viewer at http://127.0.0.1:3097/live.
Sharing requires the matching relay at the HTTPS host in `windows/net.h`.

### Timing

All times use integer milliseconds. These calibration values match the 0.12 parser. Check them against new logs after animation changes.

| Split | Calculation |
| --- | --- |
| Water | First weakpoint minus spawn |
| Limb | Interval between consecutive weakpoints minus 17,186 ms |
| Capshot | Capture or kill minus final weakpoint minus 48,099 ms |
| Last Limb | Final weakpoint minus run start |
| Shrine | Shrine enabled minus previous capture minus 15,000 ms |
| Real time | Hydrolyst finish minus encounter start plus 15,000 ms |

Negative splits are preserved. The 48,109 ms legacy reference is available to replay tests only.

### Live transport

Windows directory notifications wake the reader without scanning other files. A periodic read covers delayed notifications. Clients opt into a bounded wait of up to 1.8 s for the next revision. The relay answers immediately when the host publishes a change. Older relays use a 150 ms retry interval in a hunt and 450 ms outside. No additional port or account is required.

</details>

## Privacy & security

**The only Warframe file Eido Analyser reads is `%LOCALAPPDATA%\Warframe\EE.log`.** Check the path and connection status in **Settings → Privacy & Security**.

| | What the app does |
| --- | --- |
| ✅ **Read-only log** | Opens [`EE.log`](windows/tail.h) for reading only. Never writes to it. |
| ✅ **Game files** | Leaves Warframe files unchanged. No code injection or automated inputs. |
| ✅ **Game memory** | Calculates timings from log events without reading or writing game memory. |
| ✅ **View-only code** | The session code lets people view shared results. It gives them no remote control over your PC. |
| ✅ **Host access** | The host’s [private publishing key](windows/session.h) stays separate from the shared code. |
| ✅ **Player privacy** | The app never uploads your log, raw log lines or player names. |
| ✅ **HTTPS** | Uses encrypted connections for [live sessions](windows/net.h) and [GitHub updates](windows/desktop.h). |
| ✅ **Update integrity** | Checks the downloaded executable against the published SHA-256 hash before installing it. |

**When you host**, the relay receives connection metadata, timings and results for up to 16 recent runs. Anyone with the code can view those results. Share it only with your squad.

**On your PC**, the app saves settings in the Windows registry and optional [CSV backups](windows/archive.h) in a folder you choose. The updater removes its temporary backup after startup when Windows permits.

**The executable is unsigned.** SHA-256 detects download corruption. It cannot verify the publisher’s identity.

---

**Created by Rainbow** · Thanks to Ban for beta testing · [GitHub](https://github.com/Rinybow/eido-analyser-live)

*Eido Analyser is an independent community tool. It is not affiliated with or endorsed by Digital Extremes (DE), the developer of Warframe. No third-party tool can guarantee protection from account sanctions.*
