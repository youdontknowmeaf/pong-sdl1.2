A game of pong written in C using SDL1.2 with strict C89.

The end goal is to make it ultra portable.

Want to help?

-- Port the game!
	Adjust the source code, header, library, Makefile, etc. to help expand the access.

-- Test the game!
	Launch the game and send screenshots or propose changes to the repo!

Quick notes:
	1. Please keep your workflow suckless-style which roughly means:
		- All the settings are a C header and require recompiling on change
		- All (here make it just primary) programs are in vanilla C.
		- Don't use too many bloat/unnecessary stuff.
		All this ensures extensible support for wider ranges of platforms.
	2. ABSOLUTELY no AI generated code (If you use it to assist you/fix your mistakes/help you port - but you write the vast majority of the code that's a pass).

By the way yes - this derived from another repo (youdontknowmeaf/Pong-game) but the SDL rewrite was getting too big so I made it's own thing.
