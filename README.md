# Eido Analyser

**Live Eidolon timings for Warframe, solo or with your squad.** See Water, limb splits, Last Limb, Shrine and Capshot in a transparent overlay. Follow one Teralyst or a full night of tricaps.

**[Download v0.14.0 (test) for Windows x64](downloads/Eido-Analyser-0.14-Windows-x64.zip?raw=1)** · [What's new](CHANGELOG.md) · [English](README.md) / [Français](README.fr.md) · [Privacy & security](#privacy--security)

![Illustration of the solo dashboard and transparent Gantulyst overlay with sample timings for run 4](docs/preview.svg)

*Illustrated preview with sample timings.* **Try it without Warframe** under **Settings → Place on screen**.

## Start a hunt

Extract the ZIP and open `Eido Analyser.exe`. No installation, account or administrator rights required.

| Mode | How to start |
| --- | --- |
| **Solo** | Start hunting. Your runs stay on your PC. |
| **Host** | Select **Create session** → **Copy code**. Share one code with up to three teammates. |
| **Client** | Select **Join session** → **Paste code** → **Confirm**. The app stops reading your log and shows the host’s timings. |

**After a hunt**, open **Statistics → Night summary** for best and average times. Teralyst runs and tricaps are counted separately. Find saved runs under **Settings → History** if you enabled CSV backups.

**New code** replaces the invitation without clearing the hunt. **Revoke code** stops sharing and returns to solo. Previous viewers retain already received timings. If disconnected, the relay stops serving the code 12.5 seconds after the last upload.

**Host round trip** measures client → relay → host → relay → client about every 15 seconds, including queueing. Both players need v0.14 or later. Relay request time is shown separately.

<details>
<summary>Overlay controls, history and updates</summary>

- **Auto overlay** is on by default. **Before hunt** shows status and the Cetus countdown between hunts, including on the desktop. Green means the local log or live link is available. Amber means waiting. An estimated timer starts with ~. Disable it in Settings. Drag the text to move it. Unlock in Settings before moving or resetting the overlay.

A time sample from the Plains anchors the Cetus estimate when available. Use **Copy code** in the host window. No browser required.

- **Last Limb** and **Shrine** share a row. Toggle either in Settings. Shrine appears for Gantulyst and Hydrolyst when they spawn. Last Limb measures time from run start.
- **Size** in Settings cycles through 100%, 120%, 140% and 80%. Use Place on screen to see the actual size.
- **2/4** means a host and one active viewer. The count includes current desktop clients and web tabs, not Warframe squad members. Older clients without a temporary ID are invisible to the counter. IDs expire after 10 seconds without a poll, plus relay refresh time. Solo needs no session.
- A single tricap counts immediately, even when starting halfway through the night. Open Statistics → Night summary after the run.

Live session history lasts until stop, log rotation or exit. Squad names stay local. A question mark means an inferred frame.

## Desktop

- **Settings → Place on screen** displays movable sample timings on the desktop. Drag and save the position.
- **Settings → Choose folder** enables optional CSV backups for solo and host runs. Each observed extraction saves timings in milliseconds without player names or log lines. **Open folder** shows the files in Explorer. Disabling backups keeps existing files.

- **Settings → History** reads the 200 newest matching Eido CSV backups in your chosen folder. File modification times are UTC. Each category shows counts, best and mean of recorded positive times. Old files may lack Tera-only, Last Limb or Shrine fields. A dash means unavailable. Saving stays optional.
- **Statistics → Night summary** shows captures, full runs and best/mean real time. Teralyst-only runs are counted after exiting the Plains. Their times run from run start to capture, separate from tricap real times. Local history holds 48 attempts, and live sharing sends the most recent 16. Runs are grouped within 50 minutes of the latest encounter.
- **Settings** controls the summary at dawn, minimize to tray, diagnostics and update checks. **Check for updates** shows the installed and published versions, including betas. Startup checks are off by default. Checks use the GitHub API with repository ID 1504973666, first for downloads/version.json and then for the latest release if needed. No log or session code is sent.
- **Update now** fetches the portable EXE through the GitHub API from the matching branch or release tag. The app checks SHA-256 against the manifest or release notes. Both come from the same repository. This detects corruption but is not a publisher signature.
- Installation is available outside hunts after leaving the session. Use a writable local folder. The app keeps the previous EXE alongside the new one with a versioned .bak suffix. Select Restart after verification or reopen manually.  No elevation. If interrupted during replacement, restore the backup by renaming it to the original filename.
- **Settings** previews the overlay without Warframe. Each Eidolon replaces the previous one. Water, limb breaks and capshot stay visible together with the run number and optional dawn timer. Reconnection stays in the main window.
- **Settings → Privacy & Security** lists the local log path, active connection, data sharing, app version and source link. The reader requires a local fixed drive and rejects reparse points on the Warframe folder and EE.log.
- On network failure, retries back off from 0.5 to 8 seconds. Clients request the full available window after a disconnect. The host must still have the data.
- Display preferences use HKCU\\Software\\EidoAnalyser. Diagnostics retain eight connection events in memory only. No account, admin rights, injection or input automation. The relay sees connection metadata and numeric records. Keep the session code private.

</details>

<details>
<summary>Build instructions, timing formulas and network details</summary>

## Build

Linux x86-64, GCC, GNU ld with i386pep, Python 3, Node 24 for relay tests only.

```sh
make test build
python3 windows/package.py
```

For identical bytes use the same toolchain (Debian x86-64, GCC 14.2.0-19, GNU ld 2.44, Python 3.12.16). CI compares two builds on its own runner.

Run `node site/server.mjs` for the standalone viewer at http://127.0.0.1:3097/live.
Sharing requires the matching relay at the HTTPS host in `windows/net.h`.

## Timing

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

## Live transport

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

**On your PC**, the app saves settings in the Windows registry and optional [CSV backups](windows/archive.h) in a folder you choose. Updates keep a backup of the previous executable.

**The executable is unsigned.** SHA-256 detects download corruption. It cannot verify the publisher’s identity.

---

*Eido Analyser is an independent community tool. It is not affiliated with or endorsed by Digital Extremes (DE), the developer of Warframe. No third-party tool can guarantee protection from account sanctions.*
