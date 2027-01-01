# Changes

## 0.1.3 (2027-01-01)

- Reading or writing the SD card could fail when the badge's fast memory was
  full, in the earlier versions too. The buffers for it are now in the large
  memory.

Nothing else changed: your pilots, settings and saved games stay as they are.
If you come from 0.1.1 or older: the game now starts at the launcher's volume and
can be a lot softer than it was. Checked on the badge by script, not by hand.

## 0.1.2 (2026-12-31)

- The game starts at the volume that you set in the launcher, for the speaker
  or for headphones. Before, it always started at the loudest. The volume keys
  change it while you play; the next start takes the launcher's again.
- A short press of a gamepad's d-pad or left stick always moves the menu. The
  menus draw about 10 pictures a second, and a press that began and ended between
  two pictures was lost. Two quick presses of one button count as two.
- What you press on a gamepad while the game loads no longer works after the
  load.
- The licence file has the notice of the motion sensor's driver. The driver is
  in the app with the badge's board support; the game does not use it.

Your pilots, settings and saved games stay as they are. Tested by
script on the badge and on a PC. 0.1.2 was not played by hand.

## 0.1.1 (2026-12-28)

- The letters in the menus have their right colours from the start. Before the
  first game they were brown and patchy.
- The panel no longer blinks light blue in the briefings.
- Start on a gamepad opens the menu in flight, so save, load, options and
  quit work without the keyboard.
- The list of saved games shows a picture of the place where you saved. Saves
  of earlier versions keep their broken picture until you save over them.
- A game saved without typing a name is called after its level, "Level 1". It
  was called "-empty-", as a free slot is.
- The Multiplayer row is gone from the main menu. There is no network play,
  and going on from that page could stop the app.
- The message screens have new letters: unscii-16 by Viznut.

## 0.1.0 (2026-12-26)

The first release.

- Descent II on DXX-Rebirth (d2x) with its software renderer, on the
  Tanmatsu's 800x480 panel: about 16 frames a second in level 1 at 800x480,
  about 41 at 400x240.
- Sound at 22 kHz and the music on an emulated OPL3 chip with the DOS game's
  instrument bank.
- The badge's keyboard, a USB mouse, a USB gamepad and a USB keyboard.
- The size of the picture is a choice: Options, Graphics, Screen resolution
  (800x480, 640x480, 400x240, 320x240, 320x200).
- Saved games, pilots and settings in `/descent2` on the SD card.

Known limits:

- The films (`.mvl`) are not played.
- Loading a saved game was not proven in the tests.
- Only the first levels were played.
- In one of 37 scripted test runs of an earlier build the badge reported a
  fault while it restarted to the launcher. It reached the launcher all the
  same. The cause is not known; the restart is more careful since.
- No network play.
