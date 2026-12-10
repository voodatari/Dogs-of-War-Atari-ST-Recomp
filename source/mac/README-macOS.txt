Dogs of War (Atari ST recomp) for macOS - Apple Silicon (M1 or newer), macOS 11 or newer
=========================================================================================

THIS MAC VERSION HAS NOT BEEN TESTED ON A REAL MAC YET. It is built automatically on GitHub's
Mac machines, which have no graphics card, so it is only known to build and to start there.
If you try it, please tell us how it goes (an issue on GitHub, with the error.log file).
Intel Macs are not supported.

1. OPENING IT THE FIRST TIME
   The app is not signed with an Apple developer account, so macOS blocks it when it comes from
   the internet. Move DogsOfWar.app to Applications, then right click (or Control-click) on it,
   choose Open, and Open again in the window that appears. After that it opens normally.
   If macOS still refuses ("is damaged" or no Open button), open the Terminal and run:
       xattr -dr com.apple.quarantine /Applications/DogsOfWar.app

2. YOUR GAME FILES
   Nothing of the game is included. Start the app once: it says what is missing and creates the
   folder for your files,
       ~/Library/Application Support/Dogs of War/original
   (in the Finder: Go > Go to Folder..., and paste that path). Put one of these files there:
     - the Atari ST disk image "Dogs of War (1989)(Elite)[cr Replicants][t].st"
       (829440 bytes, CRC32 F6E84D7A; any name ending in .st), or
     - the DOW file of Pera Putnik's hard-disk version (819200 bytes, CRC32 6703B50F).
   Optional, for the Amiga music: the Amiga disk image (.adf) or the WHDLoad "Dogs Of War.lha".
   The game goes on by itself as soon as the file is there.

3. WHERE THINGS ARE KEPT
   Options (options.json), the saved game (saves), error.log and the graphics made from your game
   on the first start (assets) are in ~/Library/Application Support/Dogs of War.

4. WITH RECOMPLAUNCHER
   RecompLauncher (https://recomplauncher.com) sets it up for you: pick your file on the game's
   page and press Play. Then everything is kept in the game's own folder in the launcher.

Controls, options and everything else: README.md inside the app (DogsOfWar.app/Contents/Resources)
or on https://github.com/voodatari/Dogs-of-War-Atari-ST-Recomp
