# Where the band's sounds come from

Everything is a recording of a real instrument and may be used in a sold game. No share-alike, no non-commercial licence. The samples are not in this repo; `python instruments.py fetch` gets them into `$BAND_SAMPLES` (default `/root/band-samples`, about 6 GB), `python instruments.py build` makes the note banks and `python kit.py` the drum banks (close microphones and room apart). The commit is the one used.

| Part | Instrument | Source (github.com/...) | Commit | Licence |
|---|---|---|---|---|
| trumpet | orchestral trumpet, sustained, vibrato, staccato, harmon mute | sgossner/VSCO-2-CE | 52ceb82320 | CC0 1.0 |
| trombone | tenor trombone, sustained, staccato; for ska a second player on a 1950s Olds trombone (OldTrombone) with recorded falls | sgossner/VSCO-2-CE | 52ceb82320 | CC0 1.0 |
| trombone, ska, an octave lower | 1926 Conn baritone saxophone (Bear Sax) | sfzinstruments/karoryfer.bear-sax | 7abb3c6525 | CC0 1.0 |
| tenor | tenor saxophone (BrettTenor), sustained, staccato | sgossner/VCSL | 7f9e4b50cf | CC0 1.0 |
| tenor, ska, second player | tenor saxophone (MTG Solo Saxophones) | sfzinstruments/MTG.SoloSax | b494d25654 | **CC-BY 4.0** |
| tenor, ska, third player | alto saxophone (Weresax) | sfzinstruments/karoryfer.weresax | a4d756b21d | CC0 1.0 |
| gang | shouted voice, layered into a crowd (Merry Orks) | sfzinstruments/karoryfer.272-merry-orks | a437e2c020 | CC0 1.0 |
| melodica | Hohner Super 64 chromatic harmonica, filtered. Not a melodica: none with a usable licence was found | sgossner/VCSL | 7f9e4b50cf | CC0 1.0 |
| piano | Knight upright | sgossner/VCSL | 7f9e4b50cf | CC0 1.0 |
| bass, ska | Squier Jazz Bass, roundwound (Growlybass) | sfzinstruments/karoryfer.growlybass | 4f483268fc | CC0 1.0 |
| bass, ska, pick attack | Squier Bass VI, played with a pick (Pastabass, linguine) | sfzinstruments/karoryfer.pastabass | 90135cd026 | CC0 1.0 |
| bass, reggae and dub | Squier Bass VI, flatwound, fingered, neck pickup (Pastabass) | sfzinstruments/karoryfer.pastabass | 90135cd026 | CC0 1.0 |
| gclean, gdist, glead | green Gretsch Anniversary | sfzinstruments/karoryfer.black-and-green-guitars | b3b3249d37 | CC0 1.0 |
| gdist, glead | black Hofner Club | same | b3b3249d37 | CC0 1.0 |
| kick, hats, ride, crash, tom; snare in ska and dub | Yamaha Recording Custom 22" kick and toms, Pearl 13x6.5 and Ayotte 14x5 snares, Sabian and Zildjian cymbals (Naked Drums) | sfzinstruments/WilkinsonAudio.NakedDrums | 407732a548 | **CC-BY 4.0** |
| snare in reggae, rim, timbale (snare drum, snares off) | 13" and 14" snares (Unruly Drums) | sfzinstruments/karoryfer.unruly-drums | 9bf75c2a13 | CC0 1.0 |
| snare, songs of the sports | 12x5 steel (ice, layer in skate), 14x5 maple (surf), 14x8 aluminium rimshot (layer in dirt and snow), claps (Frankensnare) | sfzinstruments/karoryfer.frankensnare | 9151c2d79f | CC0 1.0 |
| room microphones of all drums, songs of the sports | close and far room of Naked Drums | sfzinstruments/WilkinsonAudio.NakedDrums | 407732a548 | **CC-BY 4.0** |
| fills.json: real drummers' fills, their accents and lateness | Groove MIDI Dataset v1.0.0, 173 one bar fills in rock, punk, soul and hip-hop, with the punk beats' usual velocity | storage.googleapis.com/magentadata/datasets/groove/groove-v1.0.0-midionly.zip (Google Magenta) | v1.0.0 | **CC-BY 4.0** |
| perc | tambourine, shaker, cowbell, claves, woodblock, cabasa, claps, bongos, congas | sgossner/VCSL | 7f9e4b50cf | CC0 1.0 |
| organ | drawbar organ of the Fluid R3 GM soundfont, `/usr/share/sounds/sf2/FluidR3_GM.sf2` (Debian: fluid-soundfont-gm) | Frank Wen and contributors | 3.1 | MIT |

Amps, speakers, rotary speaker, rooms, spring and tape echo are computed in render.py; no recorded impulse responses.

## To put in the credits
CC0 asks for nothing; thanks go to Versilian Studios (VSCO 2 CE, VCSL) and Karoryfer Samples. The CC-BY recordings and the MIT licence do ask for a notice (the same text is in music/CREDITS.txt):

> Naked Drums by Wilkinson Audio, SFZ version by kinwie (https://github.com/sfzinstruments/WilkinsonAudio.NakedDrums), licensed under Creative Commons Attribution 4.0 (https://creativecommons.org/licenses/by/4.0/). Changed: microphones mixed, layered with other drums, played in new music, filtered and compressed.
> Groove MIDI Dataset by Jon Gillick, Adam Roberts, Jesse Engel, Douglas Eck and David Bamman, Google Magenta (https://magenta.tensorflow.org/datasets/groove), licensed under Creative Commons Attribution 4.0 (https://creativecommons.org/licenses/by/4.0/). Changed: single fills cut out, moved to other tempos and drums.
> MTG Solo Saxophones by Music Technology Group, Universitat Pompeu Fabra (https://freesound.org/people/MTG/packs/20247/), SFZ version by kinwie (https://github.com/sfzinstruments/MTG.SoloSax), licensed under Creative Commons Attribution 4.0 (https://creativecommons.org/licenses/by/4.0/). Changed: retuned, played in new music, filtered and compressed.


> Fluid (R3) soundfont. Copyright (c) 2000-2002, 2008 Frank Wen. Released under the MIT licence.
> Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions: The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
