"""The ska song, version 2: a written lead sheet, and the band that plays it.   Used by compose.py.

Style facts looked up: about 195 bpm, bright major key, chord a bar with faster changes at the turn, lead guitar line first and
horns added to it, a break for the bass (songbpm.com, tunebat.com, hooktheory.com artist page, chorus.fm interview, all as search excerpts);
kick on one and an "and", snare on two and four, fills are quick rudiments (freedrumlessons.com, rockdrummingsystem.com excerpts);
hat locked to the upstroke guitar (musicgurus.com Rockschool ska lesson excerpt). The tune, chords and parts here are our own.

Written in A; `tr` moves it, the last two choruses go up by `lift`.
Tunes: eight eighths to a bar, '-' holds (also over the bar line), '.' rests, letter after a note:
 ! short   > hit   / slide in   * bend in   ~ vibrato   v fall
A bar listed in the push set (counted from 1) gets the next bar's chord an eighth early, with the whole band.
"""
from music import *

# ---- the songs. Each part: chords, push bars, tune
SONGS={
1:dict(bpm=195,tr=0,lift=2,feels=('off','tight'),
 bass1='A1 A1 C#2 E2 A2 F#2 E2 D2 | C#2 E2 G#2 C#3 B2 G#2 E2 D#2 | D2 D2 F#2 A2 D3 C#3 B2 G#2 | A2 E2 A2 C#3 E3 C#3 A2 A#2 | B2 F#2 B2 D3 C#3 B2 A2 E2 | D2 F#2 A2 D3 B2 A2 F#2 D#2 | E2 E2 G#2 B2 E3 D3 B2 G#2 | E2 G#2 B2 D3 C#3 B2 G#2 F#2',
 bass2='A2 A2 E2 A2 C#3 A2 E2 D2 | C#2 C#2 G#2 C#3 E3 C#3 B2 A2 | D3 A2 D3 F#3 E3 D3 B2 G#2 | A2 C#3 E3 C#3 A2 A2 . . | B2 B2 D3 F#3 D3 B2 A2 G#2 | C#3 G#2 F2 G#2 C#3 B2 G#2 F2 | F#2 F#2 A2 C#3 F#3 E3 C#3 F#2 | E2 E2 G#2 B2 E3 D3 C#3 G#2',
 intro=('A A D E A F#m D E',{1,3,5},
  'E5 . E5 C#5 E5 . F#5 A5~ | - - E5 . C#5 . B4 C#5 | D5 . D5 A4 D5 . E5 F#5~ | - - E5 . D5 . C#5 B4 | '
  'E5 . E5 C#5 E5 . F#5 A5~ | - - E5 . C#5 . A4 F#5/ | - . F#5 G#5 A5 . F#5 . | E5> - - . . . E4 G#4'),
 verse1=('A C#m D A Bm D E E',{1},
  'A4 . A4 A4 - B4 . C#5 | - - B4 G#4 - B4 - . | A4 . A4 D5 - C#5 - B4 | - - C#5~ - . . . . | '
  'D5 . D5 D5 - C#5 . D5 | - D5 C#5 B4 A4 - . . | E5~ - - D5 - - B4 - | B4~ - - - . . . .',
  '. . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . C#5! E5! . E5v | - . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . B4! D5! . E5v'),
 pre1=('Bm C#m D E F#m D Bm E',(),
  'F#4 - - B4 - - D5 - | C#5~ - - - - - . . | A4 - - D5 - - F#5 - | E5~ - - - - - . . | '
  'A4 - - C#5 - - F#5 - | F#5~ - - - - - E5 D5 | D5 - E5 - F#5 - F#5 - | G#5> . . . . E4 C#5 D5'),
 chorus1=('A A D E F#m D Bm E',{1,3,5,7},
  'E5 - - E5 - D5 - E5 | - - A5~ - - . . . | D5 - - D5 - E5 - G#5 | - - E5~ - - . C#5 D5 | '
  'E5 - - E5 - C#5 - F#5 | - - A5~ - - . . . | F#5 - F#5 - E5 - D5 E5 | - - - - - . C#5 D5',
  '. . . . . . . . | . . . . . C#5! E5! A5v | . . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . . D5! F#5! A5v | . . . . . . . . | . . . . . . . .'),
 chorus1b=('A A C#7 F#m D E A A',{1,3,5},
  'E5 - - E5 - D5 - E5 | - - A5~ - - . D5 E5 | F5 - - F5 - C#5 - F#5 | - - - - - . F#5 G#5 | '
  'A5 - - A5 - G#5 - B5 | - - G#5~ - - . F#5 G#5 | A5~ - - - - - . . | . . . . . . . .'),
 hornbreak=('F#m D Bm E',{1,2},
  'A5> . A5! F#5 A5 . E5 F#5 | - - D5 . F#5! . E5 B4 | - . B4! D5 F#5 . E5 D5 | E5v - - . . E4! F#4! G#4'),
 verse2=('A C#m D A Bm C#7 F#m E',{1},
  'A4 . A4 A4 - B4 . C#5 | - - B4 G#4 - B4 - . | A4 . A4 D5 - C#5 - E5 | - - C#5 - . . . . | '
  'D5/ . D5 D5 - C#5 . B4 | - - C#5 F5 - - C#5 - | F#5~ - - E5 - C#5 - A4 | B4~ - - - . . . .',
  '. . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . E5! F#5 A5! . | . . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . B4! D5 E5! G#5'),
 pre2=('Bm C#m D E',(),'B4 - - D5 - - F#5 - | E5~ - - - - - . . | D5 - E5 - F#5 - F#5 - | G#5> . . . . E4 C#5 D5'),
 chorus2='chorus1b',
 bridge=('F#m C#m Bm D F#m A D E',(),
  '. . . . . . . . | '*3+'F#5> . . F#5> . . . . | C#5~ - - - - - B4 C#5 | E5~ - - - - - - - | F#5~ - - - - - E5 F#5 | G#5~ - - - - . . .',
  'F#2 F#2 A2 C#3 E3 C#3 A2 F#2 | G#2 C#3 E3 G#3 F#3 E3 C#3 G#2 | B2 C#3 D3 F#3 E3 D3 C#3 A2 | D3> . . D2> . A2 C#3 D3 | '
  'F#2 - - F#2 - . A2 C#3 | A2 - - A2 - . C#3 E3 | D2 - - D2 - . F#2 A2 | E2 E2 E2 E2 E2 . . .'),
 solo=('D E C#m F#m Bm G E F#',(3,),
  '. F#5 - D5 F#5 A5 F#5 D5 | E5 - - B4 - D5 C#5 B4 | C#5 . G#5 - E5 - C#5 F#5 | - - F#5 C#5 - A4 - . | '
  'F#5 D5 B4 D5 F#5 G#5 A5 B5* | - - G5! B5 - A5 G5 D5 | E5 G#5 B5 G#5 E5 F#5 G#5 A#5 | - - - - . F#4 D#5 E5'),
 chorus3='chorus1',
 last=('A A C#7 F#m D E A A',{1,3,5},
  'E5 - - E5 - D5 - E5 | - - A5~ - - . D5 E5 | F5 - - F5 - C#5 - F#5 | - - - - - . F#5 G#5 | '
  'A5 - - A5 - B5 - C#6* | - - B5 - A5 - G#5 - | A5~ - - - - - - - | . . . . . . . .')),
# minor verse, the chorus breaks out into the major; sounds in G minor / B flat, then a step up
2:dict(home='F#m',cries=('hey','go'),bpm=202,tr=1,lift=2,feels=('tight','off'),
 intro=('F#m F#m D E F#m A D C#7',{1,3,5},
  'C#5 F#5 . E5 F#5 . C#5 A5~ | - - G#5 F#5 . E5 . C#5 | D5 F#5 . E5 F#5 . D5 G#5~ | - - A5 G#5 . F#5 . E5 | '
  'C#5 F#5 . E5 F#5 . C#5 A5~ | - - G#5 A5 . E5 . C#5 | D5 F#5 . A5 F#5 . E5 D5 | F5> - - C#5! . . . .'),
 verse1=('F#m F#m Bm F#m D A Bm C#7',(),
  '. F#4 A4 . C#5 - B4 A4 | B4 - A4 - F#4 - - . | . B4 D5 . D5 - C#5 B4 | C#5~ - - - . . . . | '
  '. D5 D5 . D5 - C#5 D5 | E5 - - C#5 A4 - - . | D5 - - C#5 - - B4 - | C#5 - F5~ - . . . .',
  '. . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . C#5! . E5! F#5v | - . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . C#5! F5! . G#5v'),
 pre1=('D E A F#m D E C#7 C#7',(),
  'A4 - - - D5 - - - | B4~ - - - - - . . | A4 - - - C#5 - - - | C#5~ - - - - - . . | '
  'D5 - - D5 - - F#5 - | E5~ - - - - - D5 E5 | F5 - F5 - G#5 - G#5 - | G#5> . . . . E4 A4 B4'),
 chorus1=('A D F#m E D A Bm E',(),
  'C#5 C#5 - A5~ - - - E5 | F#5 - - D5 - . . . | C#5 C#5 - A5~ - - - F#5 | G#5 - - E5 - . . . | '
  'D5 D5 - A5~ - - - F#5 | E5 - - C#5 - . . . | D5 D5 - F#5 - - B5~ - | - - G#5 - - - . .',
  '. . . . . . . . | . . . . . A4! D5! F#5v | . . . . . . . . | . . . . . B4! E5! G#5v | . . . . . . . . | . . . . . A4! C#5! E5v | . . . . . . . . | . . . . . . . .'),
 chorus1b=('A D F#m B7 D Dm A A',(),
  'C#5 C#5 - A5~ - - - E5 | F#5 - - D5 - - . . | C#5 C#5 - A5~ - - - G#5 | F#5 - - D#5 - - F#5 G#5 | '
  'A5 A5 - F#5 - - D5 - | A5 A5 - F5 - - D5 - | E5~ - - - - - . . | . . . . . . . .'),
 hornbreak=('F#m E D C#7',(),
  '. . . . . F#4 A4 C#5 | . . . . . E4 G#4 B4 | . . . . . D5 E5 F#5 | F5 - - . . . . .','oi . . oi . . . . | oi . . oi . . . . | oi . oi . hey . . . | hey . . hey . . . .'),
 verse2=('F#m F#m Bm F#m D E C#7 C#7',(),
  '. F#4 A4 . C#5 - B4 A4 | B4 - A4 - F#4 - - . | . B4 D5 . D5 - E5 F#5 | C#5~ - - - . . . . | '
  '. D5 D5 . D5 - C#5 D5 | E5 - - D5 B4 - - . | C#5 - - C#5 - - B4 - | C#5 - F5~ - . . . .',
  '. . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . F#5! A5 . F#5 | - . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . F5! G#5 . B5'),
 pre2=('D E C#7 C#7',(),'D5 - - D5 - - F#5 - | E5~ - - - - - D5 E5 | F5 - F5 - G#5 - G#5 - | G#5> . . . . E4 A4 B4'),
 chorus2='chorus1b',
 bridge=('G D A E G D Bm E',(),
  '. . . . . . . . | '*3+'E5> . . G#5> . . . . | B4~ - - - - - C#5 D5 | F#5~ - - - - - E5 D5 | F#5~ - - - - - G#5 A5 | B5~ - - - - . . .',
  'G2 G2 B2 D3 E3 D3 B2 G2 | F#2 A2 D3 F#3 E3 D3 A2 F#2 | E2 A2 C#3 E3 F#3 E3 C#3 A2 | E3> . . E2> . B2 D3 F#3 | '
  'G2 - - G2 - . B2 D3 | D2 - - D2 - . F#2 A2 | B2 - - B2 - . A2 F#2 | E2 E2 E2 E2 E2 . . .'),
 solo=('F#m D Bm E C#m D E F#',(),
  '. C#5 F#5 A5 . F#5 G#5 A5 | F#5 - - D5 - E5 D5 A4 | B4 D5 - F#5 E5 D5 B4 D5 | E5~ - - G#5 - E5 - . | '
  'G#5 E5 C#5 E5 G#5 A5 G#5 E5 | F#5 D5 A4 D5 F#5 A5 B5 A5 | G#5 - B5 - G#5 E5 F#5 G#5 | A#5~ - - - . F#4 B4 D#5'),
 shoutbreak=('B A G F#',(),
  '. . . . . F#4 B4 D#5 | . . . . . E4 A4 C#5 | . . . . . D5 E5 G5 | F#5 - - . . . . .','oi . . oi . . . . | oi . . oi . . . . | hey . hey . hey . . . | go . . go . . . .'),
 chorus3='chorus1',
 last=('A D F#m B7 D Dm A A',(),
  'C#5 C#5 - A5~ - - - E5 | F#5 - - D5 - - . . | C#5 C#5 - A5~ - - - G#5 | F#5 - - D#5 - - F#5 G#5 | '
  'A5 A5 - F#5 - - A5 - | A5 A5 - B5 - - B5 - | C#6~ - - - - - - - | . . . . . . . .')),
# sunny, tune on the beat over an old style verse, chorus starts away from home; sounds in G, then A
3:dict(old=True,cries=('hey','hey'),bpm=192,tr=-2,lift=2,feels=('off','tight'),
 intro=('D E C#m F#m Bm E A A',(),
  'F#5! F#5! . A5 - F#5 . E5 | G#5 - - E5 - B4 . . | E5! E5! . G#5 - E5 . C#5 | F#5 - - C#5 - A4 . . | '
  'D5! D5! . F#5 - D5 . B4 | G#5 - F#5 - E5 - D5 - | C#5 . E5 . A5~ - - - | - - - . . . E5 D5'),
 verse1=('A Bm C#m D A F#m B7 E',(),
  'C#5 C#5 - C#5 - B4 A4 - | B4 - - D5 - - . . | C#5 C#5 - C#5 - B4 G#4 - | D5 - - A4 - - . . | '
  'E4 A4 - A4 - B4 C#5 - | C#5~ - - B4 - A4 - . | B4 B4 - B4 - C#5 D#5 - | E5~ - - - . . . .',
  '. . . . . . . . | . . . . . . F#5! D5! | . . . . . . . . | . . . . . . A5! F#5! | . . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . B4! E5! . G#5v'),
 pre1=('F#m C#m D A Bm C#7 D E',(),
  'A4 - - - C#5 - - - | G#4 - C#5 - E5 - - - | D5~ - - - - - C#5 B4 | C#5~ - - - - - . . | '
  'B4 - - B4 - - D5 - | C#5 - - C#5 - - F5 - | F#5 - F#5 - F#5 - D5 - | E5> . . . . A4 B4 C#5'),
 chorus1=('D A E F#m D A Bm E',{1,3},
  'D5 - - D5 - - C#5 E5~ | - - - - C#5 - A4 - | B4 - - B4 - - A4 C#5~ | - - - . . . A4 C#5 | '
  'F#5 - - F#5 - - E5 D5 | E5~ - - - C#5 - A4 - | F#5 - - F#5 - - E5 F#5 | G#5~ - - - . A4 B4 C#5',
  '. . . . . . . . | . . . . . . . . | . . . . . . . . | . . . C#5! F#5! A5v . . | . . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . . . . .'),
 chorus1b=('D A E C#7 F#m E A A',{1,3},
  'D5 - - D5 - - C#5 E5~ | - - - - C#5 - A4 - | B4 - - B4 - - C#5 G#5~ | - - - - - . G#5 F#5 | '
  'A5 - - A5 - - G#5 F#5 | E5 - - B4 - - E5 - | C#5~ - - - - - . . | . . . . . . . .'),
 hornbreak=('A G D E',(),
  'E5! E5! . C#5 E5 . A5 - | G5! . D5 . B4 . D5 G5 | F#5! F#5! . D5 F#5 . A5 - | G#5v - - . . . B4! D5'),
 verse2=('A Bm C#m D A F#m D E',(),
  'C#5 C#5 - C#5 - B4 A4 - | B4 - - D5 - - . . | C#5 C#5 - C#5 - B4 G#4 - | D5 - - A4 - - . . | '
  'E4 A4 - A4 - B4 C#5 - | C#5~ - - B4 - A4 - . | A4 A4 - D5 - C#5 D5 - | B4~ - - - . . . .',
  '. . . . . . . . | . . . . . . F#5! B5 | - . . . . . . . | . . . . . . A5! D6 | - . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . E5! G#5 . B5'),
 pre2=('Bm C#7 D E',(),'B4 - - B4 - - D5 - | C#5 - - C#5 - - F5 - | F#5 - F#5 - F#5 - D5 - | E5> . . . . A4 B4 C#5'),
 chorus2='chorus1b',
 bridge=('Bm F#m G D Bm F#m G E',(),
  '. . . . . . . . | '*3+'F#5> . . F#5> . . . . | D5~ - - - - - C#5 D5 | F#5~ - - - - - - - | G5~ - - - - - F#5 G5 | G#5~ - - - - . . .',
  'B2 B2 D3 F#3 D3 B2 A2 B2 | C#3 A2 F#2 A2 C#3 F#3 E3 C#3 | D3 B2 G2 B2 D3 G3 F#3 E3 | D3> . . D2> . A2 C#3 D3 | '
  'B2 - - B2 - . D3 C#3 | F#2 - - F#2 - . A2 F#2 | G2 - - G2 - . B2 G2 | E2 E2 E2 E2 E2 . . .'),
 solo=('A D B7 E F#m C#7 D F#',(),
  '. A4 C#5 E5 - F#5 E5 C#5 | D5 F#5 - A5 - F#5 D5 - | D#5 . F#5 A5 - F#5 D#5 B4 | E5~ - - G#5 - B4 - . | '
  'C#5 F#5 A5 F#5 C#5 A4 C#5 F#5 | F5 G#5 B5 G#5 F5 C#5 F5 G#5 | A5 F#5 D5 F#5 A5 B5 C#6 D6* | C#6~ - - - . B4 C#5 D#5'),
 chorus3='chorus1',
 last=('D A E C#7 F#m E A A',{1,3},
  'D5 - - D5 - - C#5 E5~ | - - - - C#5 - A4 - | B4 - - B4 - - C#5 G#5~ | - - - - - . G#5 F#5 | '
  'C#6 - - C#6 - - B5 A5 | B5~ - - G#5 - - E5 - | A5~ - - - - - - - | . . . . . . . .')),
}
ORDER='count intro verse1 pre1 chorus1 chorus1b hornbreak verse2 pre2 chorus2 bridge solo chorus3 last'.split()

class Ska(Band):
    # ---- drums. Slots are eighths; .5 is a sixteenth
    FILL={ # part, slot, velocity; half bar fills start at 4
     'half':['s4 .7 s4.5 .6 s5 .9 m6 .85 m6.5 .75 f7 .95','s4 .9 h5 .85 m6 .85 f7 .95','s4 .9 s5 .7 s5.5 .7 s6 .95 s7 .95','s4 .6 s4.5 .65 s5 .7 s5.5 .75 s6 .85 s6.5 .85 s7 .95'],
     'beat':['s6 .85 s6.5 .7 s7 .95','h6 .85 m6.5 .8 f7 .95','s6 .95 f7 .95'],
     'bar':['s0 .95 s1 .7 s1.5 .7 h2 .95 h3 .75 h3.5 .75 m4 .95 m5 .75 m5.5 .75 f6 .95 f6.5 .8 f7 .95','s0 .95 s1.5 .6 s2 .9 h3 .9 s4 .95 m5 .85 m5.5 .8 f6 .95 f7 .95',
            's0 .6 s.5 .5 s1 .65 s1.5 .55 s2 .75 s2.5 .6 s3 .8 s3.5 .7 h4 .85 h4.5 .75 m5 .9 m5.5 .8 f6 .95 f6.5 .85 s7 1','s0 .95 h1 .8 s2 .95 m3 .8 s4 .95 f5 .85 s6 .95 s6.5 .8 s7 .95']}
    def fill(s,n,size='bar',k=None,kick=True):
        f=(s.R.choice(s.FILL[size]) if k is None else s.FILL[size][k]).split()
        for a,v in zip(f[::2],f[1::2]):
            s.add('snare' if a[0]=='s' else 'tom',n*8+float(a[1:]),.9,{'s':None,'h':50,'m':47,'f':43}[a[0]],float(v),'acc' if float(v)>.92 else '')
        if kick:
            for i in range({'half':4,'beat':6}.get(size,0),8,2): s.add('kick',n*8+i,.9,None,.8)
    def beat(s,feel,a,b,fills=(),crash=(),big=None,bright=False,start=True):
        "bars a..b; `fills` = {bar:size}"
        R=s.R; fills=dict(fills)
        for n in range(a,b):
            sz=fills.get(n); end={'bar':0,'half':4,'beat':6,'stop':6}.get(sz,8); k=n*8; push=n in s.push; odd=n%2
            K={'tight':['x...x...','x..xx...','x...x..x','x...xx..'],'punk':['x...xx..','x..xx...','x...xx.x','x..xx.x.'],'four':['x...x...'],'double':['x.x.x.x.','x.x.x.xx','x.xxx.x.'],'off':['x...x...','x...x..x','x..xx...'],'trad':['..x...x.','..x...xx'],'half':['x..x....','x....x.x','x..x...x'],'climb':['x.x.x.x.'],'ride':['x...xx..','x..xx...']}[feel]
            g=K[(n-a)%2] if len(K)>1 and R.random()<.7 else R.choice(K)
            for i in range(end):
                if g[i]=='x': s.add('kick',k+i,.9,None,.95 if i%4==0 else .8)
            if push and end==8: s.add('kick',k+7,.9,None,.95); s.add('crash',k+7,4,None,.93,'acc')
            sn={'trad':(),'double':(1,3,5,7),'off':(2,6),'tight':(2,6),'punk':(2,6),'ride':(2,6),'four':(0,2,4,6),'half':(4,),'climb':(2,6) if n-a>=(b-a)//2 else ()}[feel]
            for i in sn:
                if i<end: s.add('snare',k+i,.9,None,(.97 if i==6 else .92 if i in(2,4) else .86 if i%4==1 else .93)-(.04 if odd and i<3 else 0),'acc' if feel!='double' or i==3 else '')
            if feel=='trad':
                for i in(2,6):
                    if i<end: s.add('rim',k+i,.9,None,.92)
            if feel in('tight','ride','off','trad') and end==8:
                for i in R.choice([(3.5,),(4.5,),(7,),(3.5,7),()]): s.add('snare',k+i,.5,None,.28,'ghost')
            for i in range(end):
                off=i%2
                if feel=='tight': s.add('hato' if i==7 and odd and end==8 else 'hatc',k+i,.8,None,(.78 if off else .42)+(.1 if i==7 and odd else 0))
                elif feel in('off','trad'): s.add('hato' if off else 'hatc',k+i,.9,None,.86 if off else .4)
                elif feel=='double' and not off: s.add('crash' if bright or n%4>1 else 'hato',k+i,1.8,None,(.68 if i%4==0 else .58) if n%4>1 or bright else .85)
                elif feel=='punk' and not off: s.add('hato',k+i,1.6,None,.82 if i%4==0 else .7)
                elif feel=='four' and not off: s.add('crash',k+i,2,None,.62)
                elif feel=='ride' and not off: s.add('crash',k+i,2,None,.66 if i%4==0 else .56)
                elif feel=='half' and not off: s.add('ride' if n-a>=4 else 'hatc',k+i,1.8,None,.75 if i%4==0 else .6)
                elif feel=='climb':
                    v=.5+.4*(n-a)/(b-a); s.add('tom',k+i,.9,43,v+(.12 if i in(0,3,6) else -.12))
            if (n in crash or n==a and start) and not (n-1 in s.push): s.add('crash',k,6,None,.97,'acc')
            if sz in s.FILL: s.fill(n,sz,big if sz=='bar' else None)
            if sz=='flam': s.add('snare',k+7,.5,None,.95,'flam')
    # ---- bass
    def bass(s,a,b,how,vel=.85):
        "'walk': eighths up the chord, then a run into the next root. 'drive': roots, octave jumps, a run every second bar"
        R=s.R; H=s.H
        def root(c,near,lo=29,hi=47): return min((p for p in range(lo,hi+1) if p%12==chord(c)[0]),key=lambda p:abs(p-near))
        nr=root(H.at(a*8),36)
        for n in range(a,b):
            c=H.at(n*8); r=nr; q=chord(c)[1]; nx=H.at(n*8+8) if n*8+8<s.N else s.home; S=scale(0,c)
            nr=root(nx,r,31 if how=='walk' else 29,47)
            if nr==r and how=='walk': nr=root(nx,r+12 if r<40 else r-12)
            T,F5,O=r+q[1],r+7,r+12
            if how=='walk':
                up=nr>=r+3
                head=R.choice([[r,r,T,F5],[r,T,F5,O],[r,r,F5,O],[r,F5,T,F5]]) if not up else R.choice([[r,r,T,r],[r,T,r,T],[r,T,F5,T]])
                x=head[-1]; d=1 if nr>x else -1; way=[p for p in range(nr-d,x,-d) if p%12 in S and p!=x][:4]      # scale notes backwards from the goal
                if len(way)<2: way=[nr-d if nr-d!=x else nr+d]+[p for p in(F5,T,O) if p!=x][:2]          # too near: go round it
                run=way[::-1]
                if len(run)<4: run=[p for p in(F5,T,O,T) if p!=x][:4-len(run)]+run
                if R.random()<.2 and nr-run[-1]==2: run[-1]=(run[-1]+nr)//2       # half step in
                m=head+run
            else:
                m=[r]*8
                if n%2 or n==b-1:
                    d=1 if nr>r else -1; w=[p for p in range(nr-d,r,-d) if p%12 in scale(0,nx)][:2][::-1] if abs(nr-r)>2 else [F5,F5] if nr==r else [r,(r+nr)//2 if abs(nr-r)==2 else r]
                    if w: m[8-len(w):]=w
                    if n%4==1: m[3]=m[4]=O
                elif R.random()<.5: m[6]=O
            if n in s.push: m[7]=nr
            for i,p in enumerate(m): s.add('bass',n*8+i,.93,p if p>=28 else p+12,vel+(.1 if i==0 or i==7 and n in s.push else .03 if i in(3,4) else -.05 if i%2 else 0))
    # ---- guitars and keys
    def ups(s,a,b,vel=.7,organ=.5,piano=0,stop=999):
        near=71
        for n in range(a,b):
            for i in (1,3,5,7):
                k=n*8+i
                if k>=stop: return
                c=s.H.pl(k); v=inv(c,55,77,near); near=v[-1]*.6+71*.4
                for j,p in enumerate(v): s.add('gclean',k,.5,p,vel+(.08 if i in(3,7) else 0)-.03*(2-j),'up')
                if organ:
                    for p in inv(c,57,72,67): s.add('organ',k,.6,p,organ,'stac')
                if piano:
                    for p in inv(c,60,76,72): s.add('piano',k,.5,p,piano,'stac')
            if n%4==1: 
                for p in v: s.add('gclean',n*8+6,.3,p,.34,'mute')
    def power(s,a,b,how='open',vel=.84,upto=None):
        for n in range(a,b):
            for i in range(8):
                k=n*8+i
                if upto and k>=upto: return
                c=s.H.pl(k); r=next(p for p in range(max(40,40-s.tr),64) if p%12==chord(c)[0]); hit=i in(0,3,6) or i==7 and n in s.push
                if how=='pm':
                    v=vel*(.6+.4*(n-a+i/8)/(b-a)); o=hit and n-a>=(b-a)//2
                    for p in ([r,r+7,r+12] if o else [r,r+7]): s.add('gdist',k,.8,p,v+(.1 if hit else 0),'open' if o else 'pm')
                elif how=='whole':
                    if i==0:
                        for p in (r,r+7,r+12): s.add('gdist',k,7.6,p,vel,'open')
                else:
                    for p in (r,r+7,r+12): s.add('gdist',k,.95,p,vel+(.1 if hit else -.08),'open')
    def pad(s,a,b,vel=.42,m=()):
        "held organ; leaves out a note a half step from a held note of the tune m"
        near=66
        for n in range(a,b):
            v=inv(s.H.at(n*8),54,70,near); near=v[-1]
            t={q%12 for i,d,q,_ in m if d>1 and i<n*8+7 and i+d>n*8}
            for p in v:
                if not {(p+1)%12,(p-1)%12}&t: s.add('organ',n*8,7.7,p,vel,'hold')
    # ---- the singer and the horns
    def lead(s,m,vel=.86,octave=False,who='glead'):
        for k,(i,d,p,a) in enumerate(m):
            g=(m[k+1][0]-i-d) if k+1<len(m) else 9
            v=vel+(.07 if s.beat_(i,d)>=2 else -.04 if d==1 else 0)+.006*(p-72)
            art={'!':'stac','>':'','/':'slide','*':'bend','~':'vib','v':'fall'}.get(a,'vib' if d>=5 else '')
            for q in ((p,p-12) if octave else (p,)): s.add(who,i,.55 if a=='!' else d*.97 if not g else d-.12,q,v+(.08 if a=='>' else 0),art)
    def horns(s,m,mode='block',vel=.8,who=('trumpet','tenor','trombone'),top=84):
        "block: three part under the tune. octave: trumpet and tenor on it, trombone below. mix: octaves, long notes in chords. Above `top` the trumpet takes the next chord note down"
        hi=max([x[2] for x in m]+[0])+s.tr; top-=max(0,s.tr)
        for k,(i,d,p,a) in enumerate(m):
            c=s.H.pl(i); g=(m[k+1][0]-i-d) if k+1<len(m) else 9
            if d>1 and i%2 and i+1<s.N: c=s.H.at(i+1)
            if p>top: p=max(q for q in range(top-14,top+1) if q%12 in tones(c) and q<p)
            md='block' if mode=='mix' and (d>=4 or a and a in'>v') else 'octave' if mode=='mix' else mode
            x,y=under(p,c)
            if md=='block':
                if x>72 or y>68: x,y=y,x-12
                if y<43: y+=12
            else: x=p-12 if hi>74 else p; y=p-12 if hi<=82 else p-24      # one choice for the whole tune
            if x+s.tr>75: x,y=y,x-12
            if y+s.tr>70: y-=12
            v=vel+(.07 if s.beat_(i,d)>=2 else -.05 if d==1 else 0)
            art={'!':'stac','>':'acc','v':'fall','*':'scoop','/':'scoop'}.get(a,'ten' if d>=4 else 'acc' if i%2 and d>2 else 'stac' if d==1 and g else '')
            for w,q in zip(('trumpet','tenor','trombone'),(p,x,y)):
                if w in who: s.add(w,i,.6 if art=='stac' else d*.95 if not g else max(.7,d-.2),q,v+(.1 if a=='>' else 0)-(0 if w=='trumpet' else .05),art)
    def swell(s,a,b,vel=.5,rise=.03):
        "long horn chords, top voice climbing"
        near=69
        for n in range(a,b):
            c=s.H.at(n*8); t=min((p for p in range(66,79) if p%12 in tones(c)),key=lambda p:abs(p-near-1)); near=t; x,y=under(t,c); y-=12 if y>60 else 0
            for w,q in zip(('trumpet','tenor','trombone'),(t,x,y)): s.add(w,n*8,6.6,q,vel+rise*(n-a),'swell' if n==b-1 or n==a else 'ten')
    def hit(s,k,d=1,vel=.97):
        "the whole band on one short note"
        c=s.H.pl(k); r=chord(c)[0]
        s.add('kick',k,.9,None,1,'acc'); s.add('snare',k,.9,None,.95,'acc'); s.add('crash',k,d*.9,None,.97,'choke')
        g=next(p for p in range(max(40,40-s.tr),64) if p%12==r)
        for p in(g,g+7,g+12): s.add('gdist',k,d*.8,p,vel,'stac')
        for p in inv(c,55,77,72): s.add('gclean',k,.6,p,.8,'down')
        for p in inv(c,57,72,67): s.add('organ',k,.7,p,.6,'stac')

    def open(s,nm,tr):
        "start a section of the sheet; returns the tune"
        x=s.X[nm]; x=s.X[x] if isinstance(x,str) else x
        k=s.order.index(nm) if nm in s.order else 99; y=s.X[s.order[k+1] if k<len(s.order)-1 else 'verse1']; s.home=(s.X[y] if isinstance(y,str) else y)[0].split()[0]      # what the bass walks to
        s.tr=tr; s.x=x; s.sec(nm,x); return s.tune(x[2])
    def say(s,i,w,v=.85): s.add('gang',i,2,None,v,w)
    def part(s,m,a,b): return [x for x in m if a<=x[0]<b]
    def song(s):
        s.X=X=dict(SONGS[s.seed],count=('E',(),'. . . . . . . .')); s.bpm=X['bpm']; s.key=moved(X.get('home','A'),X['tr']); k0=X['tr']; f1,f2=X['feels']; k1=k0+X['lift']; P=s.part; t=s.tune
        s.order=[y for x in ORDER for y in((x,'shoutbreak') if x=='solo' and 'shoutbreak' in X else (x,))]
        s.open('count',k0)
        for i,w in enumerate('one two three four'.split()): s.add('rim',i*2,.9,None,.9); s.say(i*2,w,.9)
        s.add('snare',7,.9,None,.95,'flam')
        # intro: everybody at once on the riff, stop, two notes into the verse
        m=s.open('intro',k0)
        if X.get('old'):       # eight clean bars of old ska: brushed offbeats, walking bass, piano, horns alone on the tune
            s.beat('trad',0,8,{3:'flam',7:'half'}); s.bass(0,8,'walk',.86); s.ups(0,8,.78,.5,.55); s.horns(P(m,0,61),'octave',.86); s.lead(P(m,61,64),.85)
        else: s.beat('double',0,8,{3:'beat',7:'half'},{4}); s.bass(0,8,'drive'); s.power(0,8,upto=60); s.pad(0,7); s.lead(m,.9,octave=True); s.horns(P(m,0,58),'octave',.84)
        s.say(60 if X.get('old') else 56,'hey',.95)
        # verse 1: clean upstrokes, open hats between the beats, walking bass, lead guitar sings, horns answer
        m=s.open('verse1',k0); s.beat(f1,0,8,{3:'flam',7:'beat'}); s.lay(X.get('bass1'),.88); s.ups(0,8,.76,.45)
        if X.get('old'): s.power(4,8,'pm',.7,upto=62)
        s.lead(m,.9); s.horns(t(s.x[3]),'block',.82)
        # pre 1: floor tom and muted fifths open up, long horns, all stop on the last bar
        m=s.open('pre1',k0); s.build(m,8)
        # chorus 1: the wall. Guitar in octaves; horns first only hold and answer, then take the tune
        m=s.open('chorus1',k0); s.wall(8,{3:'beat',7:'beat'}); s.lead(m,.94,octave=True); A=t(s.x[3]); s.horns(sorted([x for x in m if x[1]>=3]+A),'block',.84); s.pad(0,8,m=m)
        m=s.open('chorus1b',k0); s.wall(7,{3:'flam'},start=False); s.lead(m,.94,octave=True); s.horns(m,'octave',.86); s.pad(0,6,m=m); s.tag(6,7)
        # horn break: brass and drums, guitars stab
        m=s.open('hornbreak',k0); sh=len(s.x)>3
        if sh: s.shouts(m)
        else: s.beat('double',0,4,{3:'half'}); s.bass(0,4,'drive',.92); s.horns(P(m,0,28),'octave',.95); s.power(0,3,'open',.8); s.lead(P(m,28,32),.85); s.ups(0,3,.7,.45); s.say(24,'hey',.95)
        for i in(0,3) if not sh else ():
            for p in(40,47,52): s.add('gdist',24+i,.8,p,.95,'stac')
        # verse 2: trumpet and sax sing, guitar answers; tight hats, muted fifths, a stop before the second half
        m=s.open('verse2',k0); s.beat(f2,0,8,{1:'flam',3:'stop',5:'beat',7:'half'}); s.lay(X.get('bass2'),.9); s.ups(0,8,.74,.4,.42); s.power(0,4,'pm',.62); s.horns(m,'unison',.92,('trumpet','tenor')); s.lead(t(s.x[3]),.86)
        for n in range(4,8): s.add('trombone',n*8,7.3,min((p for p in range(52,64) if p%12 in tones(s.H.at(n*8))),key=lambda p:abs(p-57)),.42,'ten')
        m=s.open('pre2',k0); s.build(m,4)
        # chorus 2: three part horns, crash ridden all through
        m=s.open('chorus2',k0); s.wall(7,{3:'half'},bright=True); s.lead(m,.95,octave=True); s.horns(m,'block',.86); s.pad(0,6,m=m); s.ups(0,6,.6,0,.45); s.tag(6,7,2)
        # bridge: the bass alone, two hits, then half time and wide
        m=s.open('bridge',k0)
        for n,x in enumerate(s.x[3].split('|')): s.line('bass',n,x,.97)
        s.add('crash',0,7,None,.95,'acc')
        for n in range(3):
            for i in range(0,8,2): s.add('hatc',n*8+i,.8,None,.72 if i%4 else .5)
            s.add('kick',n*8,.9,None,.9); s.add('kick',n*8+(5 if n%2 else 3),.9,None,.7)
            if n: s.add('rim',n*8+2,.9,None,.65); s.add('rim',n*8+6,.9,None,.7)
        s.hit(24); s.hit(27); s.say(24,'oi',.9); s.say(27,'oi',.95); s.say(48,'oh',.7); s.fill(3,'half',3,False); s.horns([x for x in m if x[3]=='>'],'block',.95)
        s.beat('half',4,8,{7:'half'}); s.power(4,7,'whole',.9); s.power(7,8,'open',.86,upto=61); s.pad(4,8,.45); s.lead(P(m,32,64),.95); s.swell(4,8,.5,.08)
        for n in(4,5,6):
            for i in(2,6):
                for p in inv(s.H.at(n*8+i),55,77,72): s.add('gclean',n*8+i,1.6,p,.6,'ring')
        # solo: trumpet four bars, guitar four, horns kick it along; the last bar turns to the new key
        m=s.open('solo',k0); s.beat('off',0,4,{3:'beat'}); s.beat('double',4,8,{7:'half'}); s.bass(0,7,'walk',.9); s.ups(0,4,.76,.5); s.power(4,8,'open',.78,upto=60); s.horns(P(m,0,32),'solo',.97,('trumpet',)); s.lead(P(m,32,64),.97)
        for n in range(7):
            w=('tenor','trombone') if n<4 else ('trumpet','tenor','trombone')
            for i in((3,6) if n%2==0 else (1,2) if n<4 else (3,)):
                c=s.H.at(n*8+i); top=min((p for p in range(66,75) if p%12 in tones(c)),key=lambda p:abs(p-71)); x,y=under(top,c)
                for q,p in zip(('trumpet','tenor','trombone'),(top,x,y)):
                    if q in w: s.add(q,n*8+i,.7,p,.72,'stac')
        s.line('bass',7,'F#2 F#2 F#2 F#2 - . . .'); s.say(61,'go',.95)
        if 'shoutbreak' in X: s.shouts(s.open('shoutbreak',k0))      # down four steps to the fifth of the new key
        # last two choruses, a step up: all in, then the new top line and the end
        m=s.open('chorus3',k1); s.wall(8,{3:'beat',7:'half'},bright=True); s.lead(m,.96,octave=True); s.horns(sorted(m+[x for x in A if x[0]<32]),'block',.9); s.pad(0,8,m=m); s.ups(0,7,.6,0,.45)
        m=s.open('last',k1); s.wall(7,{3:'half',5:'beat'},bright=True,start=False); s.lead(m,1); s.horns(m,'block',.93); s.pad(0,7,m=m); s.ups(0,7,.6,0,.45)
        for i in(56,59,62): s.hit(i,1 if i<62 else 4); s.say(i,'hey',.95)
        for n in(4,5,6):
            for i in(2,6): s.say(n*8+i,'hey' if n%2==0 else 'oi',.8)
        s.line('bass',7,'A2> . . A2> . . A1 -'); s.horns([(56,1,76,'>'),(59,1,76,'>'),(62,2,81,'v')],'block',1); s.lead([(56,1,81,'>'),(59,1,81,'>'),(62,2,81,'')],1,octave=True)
        for i,p in((57,50),(57.5,50),(58,47),(60,47),(60.5,43),(61,43)): s.add('tom',i,.9,p,.88)
        # one bar to leave with
        s.X=dict(X,fill=('E',(),'. . . . . . . .')); s.open('fill',k0); s.fill(0,'bar',2); s.add('crash',0,5,None,.9,'acc'); s.line('bass',0,'E2 . E2 . E2 E2 F#2 G#2')
        # twice round to the bridge; the quick song needs a horn break more between the rounds to last the 200 s of a run
        return dict(s.out(),order=s.order[:s.order.index('bridge')]+(['hornbreak'] if s.bpm>200 else [])+s.order[1:])
    def shouts(s,m):
        "crowd and band hits against floor tom; bass and guitar answer in the gaps"
        w=s.x[3].replace('|',' ').split()
        for i,x in enumerate(w):
            if x!='.': s.hit(i,1); s.say(i,x,.97); s.add('bass',i,.8,28+(chord(s.H.at(i))[0]-4)%12,.95,'stac')
            elif i<27 and i%2==0: s.add('tom',i,.9,43,.75); s.add('kick',i,.9,None,.8)
        s.lead(m,.95,octave=True)
        for i,d,p,a in m: s.add('bass',i,d*.9,p-24,.85)
        s.fill(3,'half',3,False)
    def lay(s,x,vel):
        "a written bass line, or one made up"
        if x:
            for n,l in enumerate(x.split('|')): s.line('bass',n,l,vel)
        else: s.bass(0,s.N//8,'walk',vel)
    def wall(s,b,fills,bright=False,start=True):
        s.beat('double',0,b,fills,{4},bright=bright,start=start); s.bass(0,b,'drive',.92); s.power(0,b,'open',.88)
    def build(s,m,L):
        e=L-1; s.beat('climb',0,e); s.bass(0,e,'drive',.84); s.power(0,e,'pm',.88); s.swell(0,e-1,.48,.06); s.lead(m,.92); s.ups(0,e-1,.62,0)
        k=e*8
        for i in(0,2,4,6): s.add('crash',k-8+i,2,None,.6+.05*i)
        for j in range(8): s.add('snare',k-4+j*.5,.5,None,.5+.06*j)
        s.horns(s.part(m,k-8,k+1),'block',.88); s.hit(k); s.add('bass',k,.8,40,.97,'stac'); s.fill(e,'half',0,False); s.horns(s.part(m,k+1,999),'octave',.8); s.say(k,'hey',.95); s.say(k+6,'go',.9)
    def tag(s,a,b,k=0):
        "the end of a chorus: two bars on the home chord, horns shout, band hits"
        n=b*8; s.horns(read('. . . . E5! . F#5 E5v | - . . . . . . .',a*8),'block',.92)
        for i in(0,3): s.hit(n+i)
        s.line('bass',b,'A2> . . A2> . A2 G#2 F#2' if k else 'A2> . . A2> . E2 F#2 G#2'); s.fill(b,'half',k,False)
        for i in(1,2): s.add('hatc',n+i,.8,None,.7)
        a,b=s.X.get('cries',('oi','oi')); s.say(n,a,.9); s.say(n+3,b,.95)
