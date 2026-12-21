# Overnight · Gameplay and UI

[Player character](Source/ProjectOvernightCharacter.cpp) · [Header](Source/ProjectOvernightCharacter.h) · [Source directory](Directory.md) · [Commit history](History.md)

## Following a player action

1. **Start moving.** In [the character class](Source/ProjectOvernightCharacter.cpp), `SetupPlayerInputComponent` binds actions to movement, camera look, sprint, crouch, pause and the phone. [Player animation](Source/PlayerAnimationsOvernight.cpp) reads the character state.
2. **Open the phone.** [The phone excerpt](CharacterPhone.cpp) shows how the character stops sprinting, switches focus, disables movement and later restores it. [The home screen](PhoneHomeScreenOvernight.cpp) handles app selection.
3. **Check a message or the map.** The [chat trigger](Source/ChatTriggerOvernight.cpp) and [chat UI](Source/ChatAppOvernight.cpp) connect world events to the phone. The [map](Source/MapsAppWidgetOvernight.cpp) uses the [zone system](Source/ZonesOvernight.cpp) to show the current location.
4. **Request a ride.** The [ride app](Source/UberAppWidgetOvernight.cpp) handles connection feedback, fading and travel.
5. **Pause and resume.** [Pause navigation](PauseMenuOvernight.cpp) works with the character’s pause state. [The main menu](MainMenuOvernight.cpp) handles starting a game, instructions and audio settings.

## Opening sequence and supporting systems

The [opening widget](Source/StartSequenceOvernight.cpp) advances through four stages before loading the level. `RegainFocus` in the character class restores player input after the sequence. See also the [pickup interface](Source/PickUpWidgetOvernight.cpp) and [game instance](Source/GameInstanceOvernight.h).

## Division of work

I built the controls, phone, opening sequence and menus. Unreal supplied the starting character template. Michael Zill handled inventory, dialogue, interactions and overlap handlers. The character file retains shared initialization and checks while leaving out his standalone methods. The [directory](Directory.md) also lists the earlier taxi, trigger and zone implementations.
