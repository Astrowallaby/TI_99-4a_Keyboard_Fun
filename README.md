# TI_99-4a_Keyboard_Fun

Life's too short to waste your time on backstory, so I'll keep
it short. It came to my attention that someone was selling off
a large lot of new-old-stock Hi-Tek mechanical keyboards intended for Texas Instruments 99-4A personal computers. (I'll
let you do your own research on that, suffice it to say that it was a venture that ended badly for TI.)

The 99/4A has a pretty minimal keyboard by today's standards:

[Here is a basic rundown on the hardware](http://www.mainbyte.com/ti99/keyboard/keyboard.html)

It's a simple matrix with no diodes to prevent crosstalk, so there are limits on how many keys can be held down at once without it producing phantom keystrokes, so don't expect high performance N-key rollover out of it unless you want to do some serious hacking.

My initial upload to this repo is an extremely brain-dead Arduino sketch for reading this keyboard and outputting ASCII keypresses over serial. The encoding is pretty complete; the Alpha Lock key switches the SHIFT functionality only on the letter keys; when FCTN is held down the output will be only the characters silkscreened to the front of the keys (which awkwardly includes characters like single/double quotes and the question mark), and CTRL simply subtracts 64 or 96 from ASCII codes between 64 and 127 to convert the keypress into a control key value.

This sketch should be straightforward to convert to a parallel ASCII-encoded keyboard for an Apple I/II replica, TV Typewriter, or other similar machine, but a plain Arduino (like the Nano I used for this prototype) will need a separate output latch, or you'll need to use an MCU with more pins natively, preferably one that gives you 7 contiguous bits (plus a strobe).
