# Where the band's sounds come from

Everything is a recording of a real instrument and may be used in a sold game. No share-alike, no non-commercial licence. The samples are not in this repo; `python instruments.py fetch` gets them into `$BAND_SAMPLES` (default `/root/band-samples`, about 6 GB), `python instruments.py build` makes the note banks. The commit is the one used.

| Part | Instrument | Source (github.com/...) | Commit | Licence |
|---|---|---|---|---|
| trumpet | orchestral trumpet, sustained, vibrato, staccato, harmon mute | sgossner/VSCO-2-CE | 52ceb82320 | CC0 1.0 |
| trombone | tenor trombone, sustained, staccato | sgossner/VSCO-2-CE | 52ceb82320 | CC0 1.0 |
| tenor | tenor saxophone (BrettTenor), sustained, staccato | sgossner/VCSL | 7f9e4b50cf | CC0 1.0 |
| melodica | Hohner Super 64 chromatic harmonica, filtered. Not a melodica: none with a usable licence was found | sgossner/VCSL | 7f9e4b50cf | CC0 1.0 |
| piano | Knight upright | sgossner/VCSL | 7f9e4b50cf | CC0 1.0 |
| bass, ska | Squier Jazz Bass, roundwound (Growlybass) | sfzinstruments/karoryfer.growlybass | 4f483268fc | CC0 1.0 |
| bass, reggae and dub | Squier Bass VI, flatwound, fingered, neck pickup (Pastabass) | sfzinstruments/karoryfer.pastabass | 90135cd026 | CC0 1.0 |
| gclean, gdist left | green Gretsch Anniversary | sfzinstruments/karoryfer.black-and-green-guitars | b3b3249d37 | CC0 1.0 |
| gdist right | black Hofner Club | same | b3b3249d37 | CC0 1.0 |
| kick snare rim hats ride crash, timbale (snare drum, snares off) | 20" kick, 13" and 14" snare, 14" hats, 20" ride, 16" crash (Unruly Drums) | sfzinstruments/karoryfer.unruly-drums | 9bf75c2a13 | CC0 1.0 |
| tom | 14", 15", 18" toms (Big Rusty Drums) | sfzinstruments/karoryfer.big-rusty-drums | f07ce00df3 | CC0 1.0 |
| perc | tambourine, shaker, cowbell, claves, woodblock, cabasa, claps, bongos, congas | sgossner/VCSL | 7f9e4b50cf | CC0 1.0 |
| organ | drawbar organ of the Fluid R3 GM soundfont, `/usr/share/sounds/sf2/FluidR3_GM.sf2` (Debian: fluid-soundfont-gm) | Frank Wen and contributors | 3.1 | MIT |

Amps, speakers, rotary speaker, rooms, spring and tape echo are computed in render.py; no recorded impulse responses.

## To put in the credits
CC0 asks for nothing; thanks go to Versilian Studios (VSCO 2 CE, VCSL) and Karoryfer Samples. The MIT licence does ask for its notice:

> Fluid (R3) soundfont. Copyright (c) 2000-2002, 2008 Frank Wen. Released under the MIT licence.
> Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions: The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
