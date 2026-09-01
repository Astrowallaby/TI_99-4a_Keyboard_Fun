# TI_99-4a_Keyboard_Fun

Life's too short to waste your time on backstory, so I'll keep
it short. It came to my attention that someone was selling off
a large lot of new-old-stock Hi-Tek mechanical keyboards intended for Texas Instruments 99-4A personal computers. (I'll
let you do your own research on that, suffice it to say that it was a venture that ended badly for TI.)

The 99/4A has a pretty minimal keyboard by today's standards:

[Here is a basic rundown on the hardware](http://www.mainbyte.com/ti99/keyboard/keyboard.html)

It's a simple matrix with no diodes to prevent crosstalk, so there are limits on how many keys can be held down at once without it producing phantom keystrokes, so don't expect high performance N-key rollover out of it unless you want to do some serious hacking.

So far this repo just has a couple test Arduino sketches.

* Nano_Prototype: first working model. It generates strings of all currently held down keys (within the limits as can be distinguished), so it might be a good start if the goal is to generate scancodes. (IE, for a PS/2 or USB interface.)
* jameco_behavior: This sketch is based on a read of the manual for an old Jameco parallel-encoded keyboard that used an AY-5-3276 encoder. This does simple 2-key rollover, IE, when a key is held down it blocks scanning any other keys until released. (With the exception of the modifiers, IE, alphalock, shift, ctrl, fctn.) This should be authentic behavior for most parallel ASCII-encoded keyboards from the 1970's.

Both sketches have simple key repeat-after-delay. I am working on repairing an old machine to test a parallel encoded board on, will update the repo with hardware designs/schematics when/if I get there.
