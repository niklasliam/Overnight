# Overnight

**Survival horror · Unreal Engine 5.5 · C++ · Windows · About 3 months**

A young woman is trying to get home after a night out. Her phone is the only way to read messages, check the map and request a ride. Using it means standing still on a dark street.

[**Full walkthrough · spoilers**](WALKTHROUGH.md) · [**Download the gameplay demo (54 seconds)**](https://github.com/niklasliam/Overnight/releases/download/windows-2026-06-30/Overnight-Gameplay.mp4) · [**Download the Windows game (740 MiB)**](https://github.com/niklasliam/Overnight/releases/download/windows-2026-06-30/Overnight-Windows-x64.zip) · [**Player controls**](Code/Source/ProjectOvernightCharacter.cpp) · [**All contributions**](Code/Directory.md)

[![The player stops by a car, opens the phone, reads a conversation and checks the map.](media/phone.gif)](https://github.com/niklasliam/Overnight/releases/download/windows-2026-06-30/Overnight-Gameplay.mp4)

## My role

I was the gameplay and UI programmer responsible for player controls, the in-game phone, the opening sequence and the main and pause menus. I also integrated audio and assets. Eight of us built Overnight in our third semester, with additional help from voice actors.

## Player controls

I implemented the controls in Unreal’s [character class](Code/Source/ProjectOvernightCharacter.cpp). Movement, camera look and the input bindings extend the Unreal template. I added sprinting, crouching and the transitions between gameplay, the phone and pause. The [header](Code/Source/ProjectOvernightCharacter.h) describes the division of work on this class.

[Follow the code by feature](Code/README.md) · [Browse 135 commits and asset changes](Code/History.md)

## How the phone changes player input

Try opening the phone mid-sprint. The character stops moving and the cursor appears. You can now click through messages without turning the camera. Closing the phone hands control back to the player.

| In the demo | Implementation |
| --- | --- |
| 00:13 · Open the phone | [Character input](Code/CharacterPhone.cpp) stops sprinting, checks the gameplay state, switches focus and disables movement. |
| 00:16 · Read a message and switch to the map | The [home screen](Code/PhoneHomeScreenOvernight.cpp) binds the buttons and manages the visibility of the chat, map and ride service widgets. Its [header](Code/PhoneHomeScreenOvernight.h) shows the widget references. |
| 00:43 · Pause with the phone open | The character closes the phone before the [pause menu](Code/PauseMenuOvernight.cpp) takes focus. The [main menu](Code/MainMenuOvernight.cpp) also provides settings and instructions. |

| Opening sequence | Map | Pause menu |
| --- | --- | --- |
| [![Two friends at the bar](media/intro.jpg)](media/intro.jpg) | [![Street map on the phone](media/map.jpg)](media/map.jpg) | [![Pause menu on a taped sheet of paper](media/pause.jpg)](media/pause.jpg) |

## Play on Windows

1. Download **Overnight-Windows-x64.zip** from the [release](https://github.com/niklasliam/Overnight/releases/tag/windows-2026-06-30) and extract the entire archive.
2. Open the **Windows** folder and run **ProjectOvernight.exe**. Keep the **Engine** and **ProjectOvernight** folders next to the executable.
3. Choose **Instructions** in the main menu to see the controls.

The game runs without the Unreal Editor. GitHub's automatic source archives contain only the portfolio files.

## About the source

The [source directory](Code/Directory.md) covers my work on the private RemasterBranch at `17f6467`, including earlier prototypes. The excerpts require the original Unreal project. The team created the art, animation, audio and environments. The Windows build is dated June 30, 2026. Its exact source revision is unconfirmed.
