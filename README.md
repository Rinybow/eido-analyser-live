# Eido Analyser

See **Water, limb splits, Capshot and Shrine** in a transparent overlay while you hunt Eidolons in Warframe. Track a single Teralyst or a full night of tricaps, solo or with up to three teammates.

**[Download v0.13.0 for Windows x64](https://github.com/julmaster666/eido-analyser-live/raw/refs/heads/main/downloads/Eido-Analyser-0.13-Windows-x64.zip)** · [What's new](CHANGELOG.md) · English / Français

**EE.log is read-only.** Eido Analyser reads only one game file, `%LOCALAPPDATA%\Warframe\EE.log`. It never writes to the log or modifies game files. It does not read game memory, inject code or automate inputs.

Eido Analyser is an independent community project. It is not affiliated with or endorsed by Digital Extremes (DE), the developer of Warframe.

![Illustration of the solo dashboard and transparent Gantulyst overlay with sample timings for run 4](docs/preview.svg)

*Illustration with sample timings. Try it without launching Warframe in **Settings → General → Place on screen**.*

## Start a hunt

Extract the ZIP and open `Eido Analyser.exe`. No installation, account or administrator rights required.

| Mode | What to do | What gets shared |
| --- | --- | --- |
| Solo | Start hunting. Solo is the default. | Your runs stay on your PC. |
| Host | **Create session** → **Copy code**. | The relay receives timings and results for up to 16 recent runs. Anyone with the code can view them. |
| Client | **Join session** → **Paste code** → **Confirm**. | The app stops reading your log and displays the host’s timings. |

After a hunt, open **Statistics → Night summary** to compare your best and average times. Teralyst-only runs and tricaps are counted separately.

## Privacy and transparency

- **On your PC** — The app saves preferences in the Windows registry. Optional CSV backups go to a folder you choose. Installing an update writes a new executable and keeps the previous one as a backup.
- **Online** — Player names and raw log lines never leave your PC. The relay sees connection metadata. Update checks contact GitHub without sending your log or session code.
- **Verify it yourself** — Open **Settings → Privacy & Security** to see the file path and connection status. Review the [log reader](windows/tail.h), [network code](windows/net.h) and [CSV writer](windows/archive.h).

The Windows executable is unsigned. SHA-256 checks detect file corruption. They do not authenticate the publisher. Use is at your own risk.

<details>
<summary>Overlay controls, history and updates</summary>

- **Auto overlay** is on by default. **Before hunt** shows status and the Cetus countdown between hunts, including on the desktop. Green means the local log or live link is available. Amber means waiting. An estimated timer starts with ~. Disable it in Settings → General. Drag the text to move it. Unlock in Settings before moving or resetting the overlay.

A time sample from the Plains anchors the Cetus estimate when available. Use **Copy code** in the host window. No browser required.

- **Last Limb** and **Shrine** share a row. Toggle either in General. Shrine appears for Gantulyst and Hydrolyst when they spawn. Last Limb measures time from run start.
- **Size** in General cycles through 100%, 120%, 140% and 80%. Use Place on screen to see the actual size.
- **2/4** means a host and one active viewer. The count includes current desktop clients and web tabs, not Warframe squad members. Older clients without a temporary ID are invisible to the counter. IDs expire after 10 seconds without a poll, plus relay refresh time. Solo needs no session.
- A single tricap counts immediately, even when starting halfway through the night. Open Statistics → Night summary after the run.

Live session history lasts until stop, log rotation or exit. Squad names stay local. A question mark means an inferred frame.

## Desktop

- **Settings → General → Place on screen** displays movable sample timings on the desktop. Drag and save the position.
- **Settings → Options → Choose folder** enables optional CSV backups for solo and host runs. Each observed extraction saves timings in milliseconds without player names or log lines. **Open folder** shows the files in Explorer. Disabling backups keeps existing files.

- **Settings → Options → History** reads the 200 newest matching Eido CSV backups in your chosen folder. File modification times are UTC. Each category shows counts, best and mean of recorded positive times. Old files may lack Tera-only, Last Limb or Shrine fields. A dash means unavailable. Saving stays optional.
- **Statistics → Night summary** shows captures, full runs and best/mean real time. Teralyst-only runs are counted after exiting the Plains. Their times run from run start to capture, separate from tricap real times. Local history holds 48 attempts, and live sharing sends the most recent 16. Runs are grouped within 50 minutes of the latest encounter.
- **Settings → Options** controls the summary at dawn, minimize to tray, diagnostics and update checks. **Check for updates** shows the installed and published versions, including betas. Startup checks are off by default. Checks use downloads/version.json on raw.githubusercontent.com, then api.github.com if needed. No log or session code is sent.
- **Update now** fetches the portable EXE from raw.githubusercontent.com from the matching branch or release tag. The app checks SHA-256 against the manifest or release notes. Both come from the same repository. This detects corruption but is not a publisher signature.
- Installation is available outside hunts after leaving the session. Use a writable local folder. The app keeps the previous EXE alongside the new one with a versioned .bak suffix. Select Restart after verification or reopen manually.  No elevation. If interrupted during replacement, restore the backup by renaming it to the original filename.
- **Settings → General** previews the overlay without Warframe. Each Eidolon replaces the previous one. Water, limb breaks and capshot stay visible together with the run number and optional dawn timer. Reconnection stays in the main window.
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
