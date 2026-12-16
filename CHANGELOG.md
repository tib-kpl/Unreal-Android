# Changelog

Changes of this fork ([tib-kpl/Unreal-Android](https://github.com/tib-kpl/Unreal-Android)).
Upstream changes are listed in [Andiweli/Unreal-Android](https://github.com/Andiweli/Unreal-Android/releases).

## 2.4.19

- Fix the camera drifting by itself with controller aim assist on: a creature with an
  invalid (NaN) position was picked as a target. Such actors are now ignored, and the
  engine no longer produces them (division by zero in the Bloblet movement, non-finite
  moves refused).
- Gold touch controls: add a Previous Weapon button above Next Weapon (layouts you
  already customized keep their own buttons; use Reset layout to get it).
- Move the Menu button and the settings gear away from the screen corners so they stay
  reachable on rounded screens.

## 2.4.17

- Fix the controls and buttons not answering for a while after loading a save:
  saves written from the paused menu stored the pause, so the loaded level stayed
  paused until the menu was opened and closed again. The pause is now cleared when
  a save is loaded, and no longer stored in new saves.
- Fix a crash (`moved without proper hashing`) when an object was moved by a mover
  crushing the player: the engine now corrects the object's position instead of
  aborting the game.
- The release version now goes up by itself: every published release is the previous
  one plus a patch number (2.4.17, 2.4.18...). `baseVersion` in
  `source/app/build.gradle.kts` is only raised by hand for a new minor or major version.

## 2.4.16

- Fix Return to Na Pali maps that did not load (Nagomi, NagomiSun, Toxic,
  Velora, Inter8): the game aborted on an editor-only import, so the mission
  after the statistics screen never started.
- Fix the dead end on the Return to Na Pali title screen reached by skipping
  the intro: its menu is now drawn, with the touch navigation controls.
- Fix the Return to Na Pali intro: Skip no longer throws the player back to
  the title menu. It continues the story (Intro1, Intro2, then the first level)
  and Intro2 no longer starts as a black, unplayable level. The intro also
  continues to the first level by itself when it ends instead of returning to
  the menu.
- Show the build number next to the version in the menu (2.4.16 build 45).
- The Android version code and the APK file name follow the build number, so
  every release is a distinct version.

## 2.4.10

- Use the original Unreal and Unreal Gold wordmarks in the settings menu,
  replacing the drawn U emblem and typeset imitation. Preserve the PNGs
  and their proportions; record image sources in docs/MENU_LOGOS.md.

## 2.4.9

- Refine the in-game settings overlay with a branded navigation rail, drawn
  category icons, compact setting cards and right-aligned values/defaults.
- Use consistent sliders and clearer controller focus with theme-matched
  confirmations. Keep the instant overlay, pause/resume and all existing options.

## 2.4.8

- Replace the Android settings list with a bronze/stone Unreal-themed tabbed
  menu for v200 and Gold, preserving each engine's available settings.
- Show settings as a modal window over the game, with no Activity switch or
  opening/closing animation. The game surface remains visible around the panel.
- Show each option's default value and provide a confirmed reset of Android
  settings, preserving custom touch layouts, game data and saved games.
- Open with Select + Start in either order, or F10 on a keyboard. The existing
  small gear appears only for touch input. Navigate with D-pad/stick, A/B and L1/R1.
- Keep controller single-button bindings and clear pending shortcut input on pause.
- Retry interrupted GitHub release creation/uploads using a draft, after the
  previous build passed compilation/signing but hit HTTP 502 during publication.

## 2.4.7

- Fix Gold translator messages and hints remaining English after Classic New
  Game: Windows/absolute map paths can load into anonymous packages. Resolve
  localization from the real map name before gameplay, as well as on save load.

## 2.4.6

- Visible Android editor and keyboard for classic menu text fields in both
  engines, with controller A/B to confirm/cancel.
- Shared Off/Light/Medium/Strong controller camera assistance near hostile NPCs.
- Detect incompatible patched PC packages (such as 227) before launch and
  offer to download/install retail Gold 226 in a separate folder.

## 2.4.5

- Use one consistent face and size for classic menu labels, values and help,
  including Game and Multiplayer; measure and centre text with the same face.
- Fix Gold's retail 226 player view ownership: preserve the full vertical look
  angle instead of overwriting it with the limited body pitch, and update eye
  height so holding B visibly crouches and releasing it restores the view.

## 2.4.4

- Fit translated classic list labels within their menu panel and allow
  interface sizes from 50% to 125%.
- Restore immersive Android fullscreen after SDL window-style changes and
  system bar visibility changes in both engines.
- Exchange weapon and inventory cycling on physical controllers once,
  including existing personal profiles, without reversing the upgrade on import.
- Add a live 0–100% sideways camera tilt control in both engines, defaulting
  to 25%; zero disables the effect during first-person walking.
- Keep native world coronas and lens flares in physical pixel coordinates
  instead of applying the enlarged HUD canvas scale to them.

## 2.4.3

- R3 (right-stick click) shows the objective/hint in both v200 and Gold.
  Existing installs upgrade an empty R3 or the old shipped CenterView default
  once, preserving other personal R3 actions and subsequent remapping.
  B remains crouch and Select remains the translator.

## 2.4.2

- Readable Gold menus and HUD at high resolutions: adaptive canvas size,
  restored large French fonts and correct accented glyphs in the stock fonts.
- Classic menu/HUD size and gamma controls in Android settings, applied when
  returning to the game. Gamma lifts shadow detail separately from brightness.
- Missing French texts are downloaded when starting Gold, including Return to
  Na Pali maps. Existing retail localization files are preserved.
- Loading a save restores map translations from the original map name, and
  updates cached translator messages and hints when their source text matches.
- Import the player's actual v200 bindings from its active Unreal.ini, while
  preserving buttons already customized in Gold. L3 retains its ordinary
  binding (crouch by default) alongside its modifier combinations.

## 2.4.1

- Android settings gear is now available with both v200 and Gold game files,
  including during the v200 intro, without taking focus from the controller.
- v200 touch controls support automatic/always/hidden mode, opacity and layout
  editing/reset. Its settings also provide game language selection, a restart
  and access to the game data manager.
- “Use my Unreal folder” uses an existing v200 folder directly, without copying
  its data. The selected path is remembered; ZIP import remains available.

## 2.4.0

Based on upstream Unreal Android 2.3.0, with its stability and performance fixes.

- Unreal Gold 226 support with a second native engine (Unreal and Return to Na
  Pali); the launcher picks the engine from the game data, v200 data is
  unchanged. See [docs/UNREAL_GOLD.md](docs/UNREAL_GOLD.md).
- Download and installation of the Unreal Gold disc hosted by OldUnreal, with
  the choice of language and of the location (internal storage, SD card or any
  folder), or use of an existing Unreal Gold folder.
- Android settings gear in the Gold game: on-screen controller (mode, opacity,
  layout), game language, game menu and game data location.
- Classic Unreal menus by default, enlarged on HD screens; Unreal Gold's UMenu
  windows are available in the settings. New Game offers both campaigns.
- Physical controllers with the v200 bindings and stick response; RetroTouch
  on-screen controller in menus and in game.
- Gold audio settings migrated to the Android audio driver; saving and loading
  fixed on 64-bit devices; full mesh detail.
- Smooth intro flyby, and its start message centred in every language.
- Releases are named after the app version and the build number.
