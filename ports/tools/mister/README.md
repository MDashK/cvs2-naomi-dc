# MiSTer

The game runs as ARM software on the DE10-Nano and draws through the user's Pinedra GPU core and its OpenGL
driver; we ship neither. Sound goes to `/dev/MrAudio`. MiSTer_CVS2, a Main_MiSTer build, starts the
game in the Pinedra core's place and keeps the OSD and the pads.

- Pads, and the first start's unpack shown on the OSD: `/dev/shm/cvs2-joy` (`agpl/wrapper/cvs2_joy_shm.h`). The game
  runs as `/media/fat/games/cvs2/cvs2-pinedra`, logs in `games/cvs2/logs/`.
- `build-hps.sh` builds MiSTer_CVS2 in Main_MiSTer's own toolchain container (Docker), into `build/mister`
  or `$MISTER_BUILD`.
- `package.sh VERSION OUTDIR` makes the user's package: `cvs2-mister-VERSION.tar.gz` (files below `/media/fat`,
  with a SHA-256 manifest) and `cvs2_setup.sh`, which installs it from the Scripts menu (MISTER.md);
  `CVS2_FAT=DIR` installs into a scratch root for a test.
- `build.sh VERSION OUTDIR` is the release build (CI's): the game in `Dockerfile`'s toolchain, then the two above.
- The front end and the drawing (`FRONT_SOURCES`) can be built from a profile of a run (CMake's `CVS2_PGO`: `use`
  while `port/mister/pgo/` is there, which the tree doesn't keep): about 6 % less of the drawing's time in the
  character select at 800 MHz. To make one, build with `-DCVS2_PGO=generate`, run the game on the MiSTer from the
  title through a character select and a fight (with `CVS2_FRAMES` it ends by itself and writes the profile to
  `/tmp/cvs2pgo`, `CVS2_PGO_DIR`), and copy those files into `port/mister/pgo/` of a build directory of the same
  name. The game's own modules are built without a profile.
