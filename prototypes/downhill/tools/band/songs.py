"""A song for each sport: skate, surf, dirt, ice, snow and snow2, all played by the same band and the drummer of drummer.py.   Used by compose.py.

All tunes, riffs and parts are our own; from the styles come tempo, instruments and form only. Written in A major / F sharp minor and moved by `tr`.
Tunes: a bar is 8 eighths or 16 sixteenths, '-' holds, '.' rests; marks after a note as in ska.py, and in riffs ',' = palm muted, ';' = one string alone.
Drum lines: see drummer.py. A section's `tune` tells the mix who carries the tune."""
from music import *
from ska import Ska,SONGS
from drummer import Drummer,limbs
def rd(t,off=0):
    "written tune -> [(slot, length, note, mark)], slots are eighths"
    o=[];k=off
    for b in t.strip().strip('|').split('|'):
        w=b.split();assert len(w) in(8,16),(len(w),b);c=8/len(w)
        for i,x in enumerate(w):
            if x=='-':
                if o and abs(o[-1][0]+o[-1][1]-k-i*c)<.01:o[-1][1]+=c
            elif x!='.':a=x[-1] if x[-1] in'!>/*~v,;^' else '';o.append([k+i*c,c,note(x[:-1] if a else x),a])
        k+=8
    return [tuple(x) for x in o]
class New(Ska):
    def __init__(s,name,bpm,tr,words,home='A'):
        Band.__init__(s,name,1,bpm,moved(home,tr),home);s.tr=tr;s.d=Drummer(s,words,name);s.X=dict(cries=('hey','hey'))
    def S(s,nm,ch,push=(),**kw):
        s.sec(nm,(ch,push,''));s.secs[-1].update(kw);return s.d
    def tune(s,t,off=0):return rd(t,off)
    def riff(s,t,off=0,vel=.9,bass=True,parts='gdist'):
        for i,d,p,a in rd(t,off):
            pm=a==',';hard=i%8==0 or a=='>'
            for q in([p] if a==';' else [p,p+7] if pm else [p,p+7,p+12]):s.add('gdist',i,d*.92,q,vel+(.08 if hard else -.06 if pm else 0),'pm' if pm else 'stac' if a=='!' else 'open')
            if bass:s.add('bass',i,d*.93,p-12,.95 if hard else .84,'stac' if a=='!' else '')
    def band(s,ks,cry=None):
        "stops: everybody on one short note"
        for i,k in enumerate(ks):
            s.hit(k)
            s.add('bass',k,.7,next(p for p in range(28 if s.low>27 else 30,46) if p%12==chord(s.H.pl(k))[0]),.96,'stac')
            if cry and cry[i%len(cry)]:s.say(k,cry[i%len(cry)],.95)
    def hit(s,k,d=1,vel=.97):
        s.d.hit('snare',k,1.,None,'acc');s.d.crash(k,1.,'choke');s.guitars(k,d,vel)
    def guitars(s,k,d=1,vel=.97):
        c=s.H.pl(k);r=chord(c)[0];g=next(p for p in range(40-s.tr if s.tr<0 else 40,64) if p%12==r)
        for p in(g,g+7,g+12):s.add('gdist',k,d*.8,p,vel,'stac')
        for p in inv(c,55,77,72):s.add('gclean',k,.6,p,.8,'down')
    def stabs(s,t,off=0,vel=.86,who=('trumpet','tenor','trombone'),mode='block'):s.horns(rd(t,off),mode,vel,who)
    def keys(s,t,off=0,vel=.8,part='organ',n=3):
        "a tune in block chords under its top note"
        for i,d,p,a in rd(t,off):
            for q in [p]+(under(p,s.H.pl(i)) if n>1 else [])+([p-12] if n>3 else []):s.add(part,i,.5 if a=='!' else d*.95,q,vel+(.08 if a=='>' else 0),'stac' if a=='!' else 'hold')
    def surf(s,t,off=0,vel=.92):
        for i,d,p,a in rd(t,off):s.add('trem',i,d*.99,p,vel,{'/':'slide','v':'gliss','~':'dip','!':'one','>':'one'}.get(a,'trem' if d>1 else 'one'))
    def clap(s,ks,v=.9):
        for k in ks:s.add('clap',k,.5,None,v)
    def done(s,order,sport):
        x=s.out();cut=limbs(x['parts']);print(s.style,'third hands taken away:',cut);return dict(x,order=order.split(),sport=sport)

def skate():
    "184, E major. Skate punk: snare on every offbeat eighth, octave guitar lead, palm mutes; the ska part has upstrokes, open hats and horns"
    s=New('skate',184,-5,'machine push round cross four gallop answer stairs drop late'.split());s.home='A'
    d=s.S('pick','E E',tune='glead',hard=1)                                                             # two bars: flams and a roll, then in
    d.solo(0,'L.k.L.k.SsSsHhFf');d.solo(8,'S.sSH.hHSSSSSSSS');s.lead(rd('. . . . . . . . | . . . . E5 F#5 G#5 B5'),.95,octave=True)
    s.riff('E2> - - - - - - - | E2 - - - E2 E2 E2 E2');s.say(0,'hey',1.);s.say(4,'go',.95)
    IN='C#5 - E5 A5 - G#5 E5 - | B4 - E5 G#5 - F#5 E5 - | A4 - C#5 F#5 - E5 C#5 - | D5 - F#5 A5 - B5 A5 F#5 | C#5 - E5 A5 - G#5 E5 - | B4 - E5 B5 - A5 G#5 - | F#5 - A5 F#5 D5 E5 F#5 A5 | G#5~ - - - - - . .'
    d=s.S('intro','A E F#m D A E D E',tune='glead')
    d.play(0,8,'skate','wash',1.,{3:(4,'machine'),7:(8,'push')},(4,));s.bass(0,8,'drive',.92);s.power(0,8,'open',.9);s.lead(rd(IN),.95,octave=True);s.stabs('. . . . . . . . | '*3+'. . . . . . A4! D5! | '+'. . . . . . . . | '*3+'. . . . E5! E5! . E5v',vel=.9)
    V='C#5 C#5 C#5 - A4 - B4 - | A4 - - - . . A4 B4 | C#5 C#5 C#5 - E5 - C#5 - | B4~ - - - . . E4 A4 | C#5 C#5 C#5 - A4 - B4 C#5 | D5 - - - . . C#5 B4 | D5 D5 D5 - C#5 - B4 - | C#5~ - - F5 - - . .'
    d=s.S('verse1','F#m D A E F#m D Bm C#7',tune='glead')
    d.play(0,8,'polka','tight',.9,{3:(4,'real'),7:(8,'real')},ghost=.2);s.bass(0,8,'drive',.9);s.power(0,7,'pm',.9);s.power(7,8,'open',.9,upto=62);s.lead(rd(V),.95)
    d=s.S('skank','D E C#m F#m D E A A',tune='horns',hard=0)
    d.play(0,8,'skapunk','open',.95,{3:(6,'real'),7:(8,'round')},ghost=.8);s.bass(0,8,'walk',.92);s.ups(0,8,.86,.5,.35)
    s.horns(rd('F#5! . A5! . F#5 - E5 - | E5! . G#5! . E5 - - . | E5! . G#5! . C#6 - B5 - | A5 - F#5 - C#5 - - . | F#5! . A5! . F#5 - E5 - | G#5! . B5! . G#5 - - . | A5 - - G#5 - - E5 - | E5~ - - - . . . .'),'octave',.92);s.lead(rd('. . . . . C#5 D5 E5',56),.9,octave=True)
    C='F#5 - - - E5 - D5 - | E5 - - - - - C#5 - | B4 - - E5 - - G#5 - | A5~ - - - - - G#5 F#5 | F#5 - - - A5 - F#5 - | E5 - - - - - A5 - | B5 - - G#5 - - E5 - | G#5~ - - - - - A5 B5'
    A='. . . . . . . . | . . . A5! . E5! . C#5! | . . . . . . . . | . . . F#5! . A5! . C#6v | . . . . . . . . | . . . A5! . E5! . C#5! | . . . . . . . . | . . B4! . E5! . G#5v .'
    def chorus(fl):
        d.play(0,8,'skate','crash',1.,fl,(4,),shape='abab');s.bass(0,8,'drive',.95);s.power(0,8,'open',.94);s.lead(rd(C),.97,octave=True);s.stabs(A,vel=.9);s.pad(0,8,.4)
    d=s.S('chorus','D A E F#m D A E E',tune='glead');chorus({3:(4,'cross'),7:(8,'cross')})
    d=s.S('chorusb','D E A A',tune='glead')
    d.play(0,2,'skate','crash',1.,shape='bc');s.bass(0,2,'drive',.95);s.power(0,2,'open',.94);m=rd('A5 - - - B5 - A5 - | G#5 - - - B5 - - - | C#6~ - - - - - - - | . . . . . . . .');s.lead(m,.98,octave=True);s.horns(m[:-1],'octave',.9)
    s.band((16,19,22),('hey','hey','go'));d.fill(24,16,'stairs');s.line('bass',3,'A2 . A2 . G#2 . F#2 .')
    d=s.S('drums','A A F#m E',tune='horns',hard=1,d=2.)                                                    # drums on their own, answered by the band
    d.solo(0,'SsSkHhHkMmMkFfFf');s.band((8,11),('oi','oi'));d.fill(14,4,'machine');d.solo(16,'S.sSkkH.hHkkF.fF');s.band((24,27),('oi','oi'));d.roll(28,8,.6)
    s.stabs('. . . . . . . . | E5! . . E5! . C#5 E5 A5v | - . . . . . . . | G#5! . . B5> - - . .',vel=.97)
    d=s.S('verse2','F#m C#m D A F#m C#m Bm E',tune='horns')
    d.play(0,4,'skapunk','bark',.92,{3:(4,'answer')},ghost=.9);d.play(4,8,'polka','tight',.98,{7:(8,'real')},ghost=.3);s.bass(0,4,'walk',.92);s.bass(4,8,'drive',.92);s.ups(0,4,.84,.5,.4);s.power(4,8,'pm',.9)
    s.horns(rd('. C#5 F#5 - E5 - C#5 - | E5! . E5! . G#5 - E5 - | . D5 F#5 - A5 - F#5 - | E5 - C#5 - - - . . | . C#5 F#5 - E5 - C#5 - | E5! . E5! . G#5 - B5 - | A5 - F#5 - D5 - F#5 - | G#5~ - - - - - . .'),'octave',.94);s.lead(rd('. . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . . E5 C#5 E5 | '+'. . . . . . . . | '*3+'. . . . . C#5 D5 E5'),.92)
    d=s.S('bridge','F#m F#m D D Bm Bm E E',tune='glead',hard=0,lead=1)                                    # reggae drop, then the build
    d.play(0,4,'onedrop','bark',.85,{3:(4,'drags')},ghost=.9);s.ups(0,4,.8,.55,.3)
    for n,x in enumerate('F#2 . . F#2 A2 . C#3 . | F#2 . . F#2 E2 . C#2 . | D2 . . D2 F#2 . A2 . | D2 . . D2 F#2 A2 C#3 D3'.split('|')):s.line('bass',n,x,.95)
    s.lead(rd('. . C#5/ - - - - A4 | F#4~ - - - - - . . | . . F#5/ - - - - D5 | A4~ - - - - - . . | D5 - - - F#5 - - - | B5 - - - A5 - F#5 - | G#5~ - - - - - - - | - - - - B4 E5 G#5 B5'),.95)
    d.play(4,6,'tribe','floor',.85);d.crash(48);d.roll(48,24,.3,1.);d.solo(60,'S.S.SSSS');s.bass(4,8,'drive',.88);s.power(4,8,'pm',.92,upto=62);s.swell(4,7,.55,.08);s.say(60,'one',.9);s.say(61,'two',.9);s.say(62,'three',.9);s.say(63,'four',.95)
    d=s.S('gap','A A D E',tune='glead',hard=0,d=2.)                                                        # stop time: a bass line, one crack, a pick-up
    for n,x in enumerate('A2 . C#3 A2 . E2 F#2 G#2 | A2 . E3 C#3 . A2 B2 C#3 | D3 . A2 F#2 . D2 E2 F#2 | E2 E2 G#2 B2 E3 D3 B2 G#2'.split('|')):s.line('bass',n,x,1.)
    d.play(0,3,'skapunk','bark',.95,ghost=1.);d.fill(24,16,'real');s.lead(rd('. . . . . . . . | . . . . . . . . | F#5! . . F#5! . . A5! . | G#5> - - - B5 G#5 E5 G#5'),.95);s.stabs('A4! . . A4! . . . . | A4! . . C#5! . . . . | . . . . . . . . | . . . . . . . .',vel=.9)
    d=s.S('solo','A E F#m C#7 D A Bm E',tune='glead')
    d.play(0,8,'skate','wash',1.,{3:(4,'stairs'),7:(16,'real')},(4,),shape='bacb');s.bass(0,8,'drive',.93);s.power(0,8,'open',.86)
    s.lead(rd('A5 G#5 E5 C#5 E5 - C#5 E5 | G#5 F#5 E5 B4 E5 - F#5 G#5 | A5 - C#6 A5 F#5 - A5 F#5 | F5 G#5 B5 G#5 F5 - C#5 - | D5 F#5 A5 D6 - C#6 A5 F#5 | E5 A5 C#6 A5 E5 - C#5 E5 | D5 E5 F#5 A5 B5 A5 F#5 A5 | G#5* - - - B5 - E6* -'),1.)
    s.stabs('A4! . . A4! . . . . | B4! . . B4! . . . . | C#5! . . C#5! . . . . | C#5! . . C#5! . . . . | D5! . . D5! . . . . | C#5! . . C#5! . . . . | D5! . D5! . F#5! . F#5! . | G#5> - - - - - - -',vel=.84)
    d=s.S('last','D A E F#m D E A A',tune='glead')
    d.play(0,6,'skate','crash',1.,{3:(4,'machine')},(4,),shape='bcac');s.bass(0,6,'drive',.96);s.power(0,6,'open',.95);m=rd('F#5 - - - A5 - F#5 - | E5 - - - - - A5 - | B5 - - G#5 - - E5 - | A5~ - - - - - G#5 A5 | B5 - - - A5 - F#5 - | G#5 - - - B5 - - - | C#6~ - - - - - - - | - - - - . . . .');s.lead(m,1.,octave=True);s.horns(m,'block',.94);s.pad(0,6,.42)
    for n in range(6):s.say(n*8+4,'hey' if n%2 else 'oi',.8)
    s.band((48,51,54),('hey','hey','hey'));d.solo(56,'SsssHhhhFfffSSSS');s.band((62,));s.line('bass',7,'A2 . . . E2 . . .')
    return s.done('pick intro verse1 skank chorus chorusb drums verse2 skank chorus chorusb bridge gap solo intro verse1 skank chorus chorusb drums last',1)

def surf():
    "168, A minor. Surf: tremolo picked lead through a spring tank, boom bap-bap boom bap, tom solos; ska offbeats, combo organ and saxophone"
    s=New('surf',168,3,'round gallop floor stairs tomcall round'.split(),'F#m');s.home='F#m'
    d=s.S('wave','F#m C#7',tune='trem',hard=1)                                                           # a tom call and one long slide down the neck
    d.solo(0,'FfFfFfHhHhMmFfFf');d.solo(8,'Ff..Ff..SsHhMmFF');s.surf('F#5v - - - - - - - | C#4 - F4 - G#4 - B4 -');s.add('bass',0,6,42,.95,'slide');d.crash(0)
    TH='F#4 - A4 - C#5 - - - | D5 - C#5 - B4 - A4 - | G#4 - B4 - A4 - G#4 - | F#4 - - - - - E4 - | F#4 - A4 - C#5 - F#5 - | E5 - D5 - C#5 - B4 - | C#5 - D5 - C#5 - F4 - | F#4~ - - - - - . .'
    def organ(ks,v=.6):
        for n in range(s.N//8):
            for k in ks:
                for p in inv(s.H.at(n*8+k),60,76,72):s.add('organ',n*8+k,.5,p,v,'stac')
    def low(t,v=.92):
        for n,x in enumerate(t.split('|')):s.line('bass',n,x,v)
    B1='F#2 F#2 C#3 F#2 E3 F#2 C#3 E2 | F#2 F#2 C#3 F#2 E3 C#3 A2 F#2 | '
    d=s.S('theme1','F#m F#m E F#m F#m Bm C#7 F#m',tune='trem')
    d.play(0,8,'surf','ride',.95,{3:(4,'gallop'),7:(8,'floor')},(4,),ghost=.25);low(B1+'E2 E2 B2 E2 D3 E2 B2 G#2 | F#2 F#2 C#3 F#2 E3 C#3 E2 F#2 | '+B1.split('|')[0]+'| B1 B1 F#2 B1 A2 F#2 D2 B1 | C#2 C#2 G#2 C#2 B2 G#2 F2 C#2 | F#2 F#2 C#3 F#2 E3 C#3 A2 F#2');s.surf(TH)
    for n in range(8):
        for i,q in((2,1),(3,1),(6,1)):
            for p in inv(s.H.at(n*8+i),52,72,64):s.add('gclean',n*8+i,.6,p,.72,'down')
    d=s.S('theme2','D A Bm F#m D A C#7 C#7',tune='trem horns')                                            # the ska half: chops on the offbeat, sax on the tune
    d.play(0,8,'skapunk','open',.95,{3:(4,'round'),7:(8,'real')},ghost=.6);s.bass(0,8,'walk',.92);s.ups(0,8,.9,.6)
    m=rd('F#5 - - D5 A4 - D5 - | E5 - - C#5 A4 - - . | D5 - - B4 F#4 - B4 - | C#5 - A4 - F#4 - - . | F#5 - - D5 A4 - D5 - | E5 - - A5 - - E5 - | F5 - - G#5 - - F5 - | C#5 - - - - - . .');s.horns(m,'unison',.95,('tenor',));s.horns(m[14:],'octave',.8,('trumpet',));s.surf('. . . . . . . . | . . . . . . A5 - | - . . . . . . . | . . . . . . F#5 - | - . . . . . . . | . . . . . . . . | . . . . . . . . | C#5 - D5 - F5 - G#5 -')
    d=s.S('chorus','A E F#m C#m D A Bm C#7',tune='trem')                                                  # sun out: major, ride bell, organ and gang
    d.play(0,8,'motown','belloff',.98,{3:(4,'round'),7:(8,'stairs')},(4,));s.bass(0,8,'drive',.93);s.surf('A5 - - - E5 - C#5 - | B4 - E5 - G#5 - - - | F#5 - - - C#5 - A4 - | G#4 - C#5 - E5 - - - | D5 - F#5 - A5 - - - | C#5 - E5 - A5 - - - | F#5 - - - D5 - B4 - | F5 - G#5 - B5 - G#5 -')
    organ((1,3,5,7),.7);s.power(0,8,'whole',.8)
    for n in range(0,8,2):s.say(n*8+6,'oh',.75);s.say(n*8+14,'hey',.8)
    d=s.S('toms','F#m F#m F#m F#m Bm Bm C#7 C#7',tune='horns trem',hard=1,d=2.5)                         # the solo: single strokes over the toms, accents wander
    for n,w in enumerate(('FffFffFffFffFfFf','HhhHhhMmmMmmFfFf','FffFffFffHhhHhHh','SssSssHhhHhhMmFf','FfFfHhHhFfFfMmMm','FffHhhFffHhhMmFf','SssHssHssHssSsHh','SsSsHhHhMmMmFFFF')):d.solo(n*8,w)
    d.crash(0);d.crash(32)
    for k,c in((0,'hey'),(16,'hey'),(32,'go')):
        for p in inv(s.H.at(k),52,72,66):s.add('gclean',k,2,p,.9,'ring');s.add('organ',k,.6,p+12,.7,'stac')
        s.add('bass',k,1.6,next(p for p in range(28,44) if p%12==chord(s.H.at(k))[0]),.95);s.say(k,c,.85)
    s.surf('. . . . . . . . | '*6+'C#5 - - - - - - - | F5 - G#5 - B5 - C#6 -');s.horns(rd('. . . . . . . . | '*3+'. . . . C#5! . F#5v - | . . . . . . . . | . . . . D5! . F#5v - | . . . . . . . . | . . . . F5! . G#5v -'),'block',.95)
    d=s.S('tube','D D A A Bm Bm C#7 C#7',tune='trem',hard=0,lead=1)                                       # inside the wave: half time, everything rings
    d.play(0,7,'half','bell',.85,{3:(4,'tomcall')},(4,),ghost=.3);d.roll(56,16,.25,1.);s.surf('F#5~ - - - - - - - | A5 - - - F#5 - D5 - | E5~ - - - - - - - | C#5 - - - E5 - A5 - | F#5~ - - - - - - - | D5 - - - B4 - D5 - | F5~ - - - - - - - | G#5 - - - B5 - - -')
    for n in range(8):
        v=inv(s.H.at(n*8),50,72,64)
        for j,p in enumerate(v+[v[1],v[0],v[1]]):s.add('gclean',n*8+j,2.5,p,.62,'ring')
        s.add('bass',n*8,3.6,next(p for p in range(28,44) if p%12==chord(s.H.at(n*8))[0]),.9);s.add('bass',n*8+5,2.6,next(p for p in range(28,44) if p%12==chord(s.H.at(n*8))[0])+7,.82)
    s.pad(0,8,.5)
    d=s.S('rip','F#m F#m Bm Bm F#m F#m C#7 F#m',tune='trem',lead=1)                                        # one string, all sixteenths, over the floor tom
    d.play(0,8,'jungle','floor',.95,{1:(4,'tomcall'),3:(4,'gallop'),5:(4,'real'),7:(8,'round')},(4,));s.surf('F#4 - - F#5 E5 - C#5 - | A4 - G#4 - F#4 - - - | B4 - - B5 A5 - F#5 - | D5 - C#5 - B4 - - - | F#4 - - F#5 E5 - C#5 - | A4 - B4 - C#5 - E5 - | F5 - E5 F5 G#5 - B5 - | A5/ - F#5 - - - . .')
    for n in range(8):
        r=next(p for p in range(28,44) if p%12==chord(s.H.at(n*8))[0])
        for i in range(8):s.add('bass',n*8+i,.9,r+(12 if i==3 else 7 if i==6 else 0),.94 if i in(0,3,6) else .82)
        for p in inv(s.H.at(n*8),52,72,64):s.add('gclean',n*8,1.4,p,.8,'ring');s.add('gclean',n*8+3,.6,p,.7,'down')
    d=s.S('sax','Bm E A F#m Bm C#7 F#m F#m',tune='horns')                                                  # tenor out in front of the ska band
    d.play(0,8,'ska','open',.95,{3:(4,'drags'),7:(8,'stairs')},ghost=1.);s.bass(0,8,'walk',.93);s.ups(0,8,.9,.65,.35)
    s.horns(rd('. B4 D5 F#5 - E5 D5 B4 | G#5 - E5 B4 - D5 E5 - | C#5 E5 A5 - G#5 E5 C#5 E5 | F#5 - - - C#5 - A4 - | . B4 D5 F#5 - A5 F#5 D5 | F5 - G#5 F5 C#5 - B4 G#4 | A4 C#5 F#5 - A5 - F#5 - | F#5~ - - - - - . .'),'unison',1.,('tenor',));s.horns(rd('D5! . . D5! . . . . | E5! . . E5! . . . . | C#5! . . C#5! . . . . | A4! . . A4! . . . . | D5! . . D5! . . . . | F5! . . F5! . . . . | A4! . . A4! . . . . | . . . . . . . .'),'block',.6,('trumpet','trombone'))
    d=s.S('last','F#m F#m E F#m F#m Bm C#7 F#m',tune='trem horns')
    d.play(0,7,'surf','crash',1.,{3:(4,'floor')},(4,),ghost=.2,shape='bcbc');low(B1+'E2 E2 B2 E2 D3 E2 B2 G#2 | F#2 F#2 C#3 F#2 E3 C#3 E2 F#2 | '+B1.split('|')[0]+'| B1 B1 F#2 B1 A2 F#2 D2 B1 | C#2 C#2 G#2 C#2 B2 G#2 F2 C#2 | F#2> . . F#2> . . F#2> .',.95);s.surf(TH.rsplit('|',1)[0]+'| F#5> . . F#5> . . F#4v -');s.horns(rd(TH.rsplit('|',1)[0],0),'octave',.9);s.ups(0,7,.8,.6)
    for k in(56,59,62):s.hit(k,1);s.say(k,'hey',.9)
    d.fill(57,4,'floor',False);d.fill(60,4,'floor',False)
    return s.done('wave theme1 theme2 chorus toms rip sax chorus tube theme1 theme2 toms rip chorus tube theme1 sax last',2)

def dirt():
    "202, D minor, low D. Hardcore punk with low brass: D-beat, muted chugs, shouted choruses, half time breakdowns where kick and guitars are one"
    s=New('dirt',202,-4,'press sextet round gallop threes unison floor'.split(),'F#m');s.low=26;s.home='F#m'
    d=s.S('kick','F#m F#m',tune='glead',hard=1)
    d.solo(0,'c...S..Sc...S.SS');d.solo(8,'FfFfFfFfSSSSSSSS');s.riff('F#2> - - F#2> - - F#2 G#2 | A2> - G#2> - F#2, F#2, F#2, F#2,');s.say(0,'go',1.);s.say(3,'go',1.)
    R1='F#2 F#2, F#2, A2 F#2, F#2, B2 A2 | F#2 F#2, F#2, C3 B2 - A2 - | F#2 F#2, F#2, A2 F#2, F#2, B2 A2 | D3 - C#3 - A2 - G#2 - | '
    d=s.S('riff','F#m F#m F#m D F#m F#m F#m D',tune='horns',lead=-1,hard=1,d=.8)
    d.play(0,8,'dbeat','wash',1.,{1:(2,'flams'),3:(4,'threes'),5:(4,'real'),7:(8,'gallop')},(4,),shape='abab');s.riff(R1*2)
    LO='F#4> - - A4! . . B4 A4 | F#4 - - . C5> - B4! . | F#4> - - A4! . . B4 A4 | D5> - C#5! . A4 - G#4 - | ';s.horns(rd(LO*2),'octave',.98,('tenor','trombone'))
    V='F#2, F#2, F#2, F#2, F#2, F#2, F#2, F#2, | D2, D2, D2, D2, E2, E2, E2, E2, | '
    d=s.S('verse1','F#m D/E F#m D/E F#m D/E Bm C#7',tune='glead')
    d.play(0,8,'dbeat','tight',.95,{1:(2,'press'),3:(4,'real'),5:(2,'press'),7:(8,'press')},(4,),shape='aabc');s.riff(V.replace('D2','D3').replace('E2','E3')*3+'B2, B2, B2, B2, B2, B2, B2, B2, | C#3 - - C#3 - - C#3 -')
    s.lead(rd('F#5 F#5 . F#5 A5 F#5 - . | . . . . A4 B4 C#5 E5 | F#5 F#5 . F#5 A5 B5 - A5 | F#5 - E5 - . . . . | F#5 F#5 . F#5 A5 F#5 - . | . . . . A4 B4 C#5 E5 | D5 D5 . D5 F#5 - D5 - | C#5~ - - F5 - - G#5 -'),.96)
    d=s.S('chorus','D E F#m A D E C#7 C#7',tune='glead horns')
    d.play(0,8,'dbeat','crash',1.,{3:(4,'sextet'),7:(8,'sextet')},(4,),shape='bcbc');s.power(0,8,'open',.96);s.bass(0,8,'drive',.97)
    m=rd('A5 - - A5 - - F#5 - | G#5 - - - B4 - E5 - | A5 - - A5 - - C#6 - | C#6 - B5 - A5 - - - | A5 - - A5 - - F#5 - | B5 - - G#5 - - E5 - | F5~ - - - - - - - | G#5~ - - - - - - -');s.lead(m,.97,octave=True);s.horns(m,'octave',.86,('tenor','trombone'))
    for n in range(0,6,2):s.say(n*8,'hey',.95);s.say(n*8+3,'hey',.95);s.say(n*8+8,'go',.95)
    s.say(48,'oh',.95);s.say(56,'oh',1.)
    # the breakdown: written kicks, the guitars play nothing but them
    BK=['x..x..x.....x.x.','x..x..x...x.xx..','x..x..x.....x.x.','x.xx.x..x.x.xxxx']
    d=s.S('break','F#m F#m F#m F#m F#m F#m F#m C#7',tune='horns',hard=1,lv=.4)
    d.play(0,8,'half','crash',.95,{7:(8,'unison')},(4,),ghost=0,line=BK)
    for n in range(8):
        for q,c in enumerate(BK[n%4]):
            if c=='x' and not(n==7 and q>7):
                p=42 if q<8 or n%2==0 else {10:45,12:44,13:43,8:47}.get(q,42)
                for z in(p,p+7):s.add('gdist',n*8+q/2,.8 if q%8 else 1.2,z,.98 if q==0 else .9,'open' if q in(0,12) else 'pm')
                s.add('bass',n*8+q/2,.8,p-12,.95)
    for n in(0,2,4,6):s.say(n*8+4,'oi',1.);s.say(n*8+12,'hey',1.)
    s.horns(rd('F#4> - - - . . . . | . . . . . . A4! G#4! | F#4> - - - . . . . | C5> - B4! . A4! . G#4! . | F#4> - - - . . . . | . . . . . . A4! G#4! | F#4> - - - C5> - - - | C#5> - - - . . . .'),'octave',1.,('trumpet','tenor','trombone'))
    d=s.S('verse2','Bm Bm F#m F#m D D C#7 C#7',tune='horns')
    d.play(0,4,'rock','wash8',1.,{3:(4,'round')},ghost=.4);d.play(4,8,'dbeat','wash',1.,{7:(16,'real')});s.riff('B2 B2, B2, B2 B2, B2, D3 B2 | B2 B2, B2, B2 B2, B2, E3 D3 | F#2 F#2, F#2, F#2 F#2, F#2, A2 F#2 | F#2 F#2, F#2, F#2 F#2, F#2, B2 A2 | D3, D3, D3, D3 D3, D3, D3, D3 | D3, D3, D3, D3 E3, E3, E3, E3 | C#3 - - C#3 - - C#3 - | C#3> . . . . . . .')
    s.horns(rd('. . D5! D5! F#5 - D5 - | . . D5! D5! E5 - F#5 - | . . C#5! C#5! F#5 - C#5 - | . . C#5! C#5! E5 - C#5 - | F#5> - - - D5 - - - | F#5> - - - G#5 - - - | F5~ - - - - - - - | - - . . . . . .'),'octave',.94)
    d=s.S('skank','F#m A Bm C#7 F#m A D C#7',tune='horns',hard=0,lead=1)                                   # the ska half of ska-core: chops, walking bass, low brass
    d.play(0,8,'skapunk','open',.98,{3:(4,'round'),7:(8,'real')},ghost=.8);s.bass(0,8,'walk',.95);s.ups(0,8,.92,.4)
    s.horns(rd('C#5! . F#5! . E5 - C#5 - | E5! . A5! . E5 - - . | D5! . F#5! . B5 - A5 - | G#5! . F5! . C#5 - - . | C#5! . F#5! . E5 - C#5 - | E5! . A5! . C#6 - - . | A5 - F#5 - D5 - F#5 - | F5> - - - . . . .'),'block',.98)
    d=s.S('mob','F#m F#m A B',tune='glead',hard=1,d=2.5)                                                  # drums and voices only
    d.solo(0,'F.ffF.F.ffF.S.S.');d.solo(8,'F.ffF.F.ffF.SSSS');d.solo(16,'F.ffF.H.hhH.S.S.');d.solo(24,'S.S.S.S.SSSSSSSS')
    for i,w in((4,'oi'),(6,'oi'),(12,'oi'),(14,'oi'),(20,'oi'),(22,'oi'),(24,'hey'),(26,'hey'),(28,'hey'),(30,'go')):s.say(i,w,1.)
    s.riff('F#2> - - - . . . . | F#2> - - - . . . . | A2> - - - . . . . | B2> - - - - - - -',vel=.96)
    d=s.S('solo','F#m D A E F#m D C#7 C#7',tune='glead')
    d.play(0,8,'dbeat','crash',1.,{3:(4,'press'),7:(8,'floor')},(4,),shape='cbcb');s.power(0,8,'open',.92);s.bass(0,8,'drive',.96)
    s.lead(rd('F#5 A5 F#5 C#5 F#5 A5 B5 A5 | F#5 D5 A5 D5 F#5 D5 A4 D5 | E5 C#5 A4 C#5 E5 A5 C#6 A5 | B5 G#5 E5 G#5 B5 - G#5* - | C#6 A5 F#5 A5 C#6 A5 F#5 A5 | D6 A5 F#5 A5 D6 A5 F#5 A5 | B5 G#5 F5 G#5 B5 G#5 F5 G#5 | C#6* - - - B5 - G#5 -'),1.)
    d=s.S('last','D E F#m A D E F#m F#m',tune='glead horns')
    d.play(0,6,'dbeat','crash',1.,{3:(4,'machine')},(4,),shape='cbcb');s.power(0,6,'open',.96);s.bass(0,6,'drive',.97);m=rd('A5 - - A5 - - F#5 - | G#5 - - - B4 - E5 - | A5 - - A5 - - C#6 - | C#6 - B5 - A5 - - - | D6 - - D6 - - A5 - | B5 - - G#5 - - E5 - | F#5> - - F#5> - - F#5! F#5! | F#5> - - - - - . .');s.lead(m,1.,octave=True);s.horns(m,'octave',.95)
    for n in range(0,6,2):s.say(n*8,'hey',.95);s.say(n*8+3,'hey',.95);s.say(n*8+8,'go',.95)
    s.riff('F#2> - - F#2> - - F#2! F#2! | F#2> - - - - - . .',48,.98)
    for k in(48,51,54,55,56):d.crash(k,1.);d.hit('snare',k,1.,None,'acc')
    d.fill(49,4,'press',False);d.fill(52,4,'round',False);d.solo(57,'FfFfFfFfSSSS.');s.say(48,'oi',1.);s.say(51,'oi',1.);s.say(56,'hey',1.)
    return s.done('kick riff verse1 chorus break skank verse2 chorus mob solo riff verse1 chorus skank break verse2 chorus mob riff solo last',3)

def ice():
    "174, C major with minor verses. Two-tone in a hockey arena: organ stabs lead, a drum line plays cadences, the stand claps and shouts"
    s=New('ice',174,3,'flams four clave drags unison threes'.split());s.home='F#m'
    CAD=('X.x.XxxxX.xxX.X.','XxxXxxXxX.X.L.L.','X.xxXxxxXxxXxxXx','L.xxL.xxXXXXX...');BD=('B...b...B..bB...','B..b..b.B.B.B...','B...b...B..b..b.','B...B...BBBBB...')
    d=s.S('march','A A',tune='organ',hard=1,d=1.5)
    d.line(0,CAD[0],BD[0]);d.line(8,CAD[3],BD[3]);s.clap((2,6,8,10));s.keys('A4! . . A4! . C#5! E5! . | A5> - - . E5! E5! A5> -',vel=.95,n=4);s.say(14,'hey',1.)
    H='A5! . E5! . C#5! . E5! A5! | . . F#5! . D5! . F#5! A5! | G#5! . E5! . B4! . E5! G#5! | A5> - - - E5! E5! . . | A5! . E5! . C#5! . E5! A5! | . . F#5! . D5! . F#5! B5! | B5! . G#5! . E5! . F#5! G#5! | A5> - - - - - . .'
    d=s.S('anthem','A D E A A D E A',tune='organ',hard=1,d=.8,lv=1.3)
    d.play(0,8,'twotone','wash',.95,{3:(4,'four'),7:(8,'flams')},(4,));s.keys(H,vel=.95,n=4);s.bass(0,8,'walk',.93);s.ups(0,8,.8,0,.5);s.clap([n*8+k for n in range(8) for k in(2,6)],.7)
    for n in(3,7):s.say(n*8+4,'hey',.95);s.say(n*8+5,'hey',.95)
    s.stabs('. . . . . . . . | '*3+'E5> - - . . . . . | '+'. . . . . . . . | '*3+'E5> - - - . . . .',vel=.85)
    d=s.S('verse1','F#m Bm F#m C#7 F#m Bm C#7 F#m',tune='horns')
    d.play(0,8,'twotone','bark',.88,{3:(4,'clave'),7:(6,'real')},ghost=.9);s.bass(0,8,'walk',.95);s.ups(0,8,.88,.0,.6)
    s.horns(rd('F#4! A4! C#5! . C#5! . B4! A4! | B4! D5! F#5! . D5 - - . | C#5! . A4! . F#4! . A4! . | F4! G#4! C#5! . . . . . | F#4! A4! C#5! . E5! . C#5! A4! | B4! D5! F#5! . B5 - - . | G#5! . F5! . C#5! . B4! G#4! | F#4> - - - . . . .'),'octave',.92,('trumpet','tenor'))
    s.keys('. . . . . . . . | . . . . . . . F#5! | . . . . . . . . | . . . . G#5! . B5! G#5! | . . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . F#5! . A5! F#5!',vel=.85)
    d=s.S('chorus','D A E A D A B7 E',tune='horns organ')
    d.play(0,8,'motown','belloff',1.,{3:(4,'unison'),7:(8,'threes')},(4,));s.bass(0,8,'drive',.95);s.power(0,8,'open',.86);s.clap([n*8+k for n in range(8) for k in(2,6)],.8)
    m=rd('A5 - A5 - F#5 - D5 - | C#5 - E5 - A5 - - . | G#5 - G#5 - E5 - B4 - | E5 - C#5 - E5 - - . | A5 - A5 - F#5 - D5 - | C#5 - E5 - A5 - C#6 - | B5 - - A5 - - F#5 - | G#5~ - - - - - . .');s.horns(m,'block',.95);s.keys('A5 - A5 - F#5 - D5 - | C#5 - E5 - A5 - - . | G#5 - G#5 - E5 - B4 - | E5 - C#5 - E5 - - . | A5 - A5 - F#5 - D5 - | C#5 - E5 - A5 - C#6 - | B5 - - A5 - - F#5 - | G#5 - - - - - . .',vel=.8)
    for n in(1,3,5):s.say(n*8+6,'hey',.95)
    s.say(62,'go',1.)
    d=s.S('line','A A A A A A A A',tune='organ',hard=1,d=2.)                                               # the drum line alone, organ and stand answer
    for n,(c,b) in enumerate(((0,0),(1,1),(2,2),(3,3),(0,1),(2,0),(1,2))):d.line(n*8,CAD[c],BD[b])
    d.line(56,'XxXxXxXxXXXXX...','B.b.B.b.BBBBB...');s.clap([n*8+k for n in range(7) for k in((2,3,6) if n%2==0 else (2,6))],.95)
    s.keys('. . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . . . E5! A5! | . . . . . . . . | . . . . . . . . | . . . . . . . . | A4! A4! C#5! C#5! E5! E5! A5> -',vel=1.,n=4)
    for n in(1,3,5):s.say(n*8+4,'hey',1.);s.say(n*8+6,'hey',1.)
    for i,w in enumerate('one two three four'.split()):s.say(56+i,w,1.)
    d=s.S('stomp','F#m F#m D D A A C#7 C#7',tune='glead horns',hard=1,lv=.2)                              # half time, the whole rink on its feet
    d.play(0,8,'stomp','crash',.98,{3:(4,'four'),7:(8,'unison')},(4,),shape='abac');s.power(0,8,'whole',.94);s.bass(0,8,'drive',.9);s.clap([n*8+4 for n in range(8)],1.)
    m=rd('F#5 - - - C#5 - - - | A4 - B4 - C#5 - - - | D5 - - - F#5 - - - | A5 - - - F#5 - D5 - | E5 - - - A5 - - - | C#6 - - - A5 - E5 - | F5 - - - - - - - | G#5 - - - B5 - . .');s.lead(m,.98,octave=True);s.horns(m,'octave',.85);s.keys('. . . . . . F#5! F#5! | . . . . . . . . | . . . . . . A5! A5! | . . . . . . . . | . . . . . . A5! A5! | . . . . . . . . | . . . . . . . . | . . . . . . . .',vel=.9)
    for n in range(0,8,2):s.say(n*8+4,'oi',.95)
    d=s.S('verse2','A C#m D E A C#m Bm E',tune='horns',lead=1)                                            # sunny side: trombone sings, piano on the chops, four to the floor
    d.play(0,8,'twotone','sixteen',.85,{3:(4,'drags'),7:(8,'four')},ghost=.5);s.bass(0,8,'walk',.95);s.ups(0,8,.88,.45,.6)
    s.horns(rd('E4 - A4 - C#5 - B4 A4 | G#4 - E4 - G#4 - - . | F#4 - A4 - D5 - C#5 A4 | B4 - - - G#4 - . . | E4 - A4 - C#5 - B4 A4 | G#4 - C#5 - E5 - - . | D5 - C#5 - B4 - A4 - | B4 - - - . . . .'),'unison',1.,('trombone',));s.horns(rd('. . . . . . . . | . . . . . . E5! G#5! | . . . . . . . . | . . . . . . G#5! B5! | . . . . . . . . | . . . . . . G#5! C#6! | . . . . . . . . | . . . . G#5! . B5! .'),'octave',.85,('trumpet','tenor'))
    d=s.S('solo','F#m D A E F#m D C#7 C#7',tune='organ')
    d.play(0,8,'skapunk','ride',1.,{3:(4,'real'),7:(16,'real')},(4,),ghost=.7);s.bass(0,8,'walk',.95);s.ups(0,8,.86,0,.5);s.power(4,7,'pm',.85)
    s.keys('F#5 A5 F#5 C#5 A4 C#5 F#5 A5 | A5 - F#5 D5 A4 D5 F#5 A5 | C#6 - A5 E5 C#5 E5 A5 C#6 | B5 - G#5 E5 B4 - . . | F#5! F#5! A5! . F#5! F#5! C#5! . | F#5! F#5! A5! . D6! . A5! . | G#5 F5 C#5 F5 G#5 F5 G#5 B5 | C#6 - - - B5 - G#5 -',vel=.98,n=1)
    s.keys('. . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . . . G#4! B4! | . . . . . . . . | . . . . . . . . | . . . . . . . . | . . . . . . . .',vel=.8)
    d=s.S('last','D A E A D E A A',tune='horns organ')
    d.play(0,6,'motown','crash',1.,{3:(4,'flams')},(4,),shape='bcbc');s.bass(0,6,'drive',.96);s.power(0,6,'open',.88);s.clap([n*8+k for n in range(6) for k in(2,6)],.85)
    T='A5 - A5 - F#5 - D5 - | C#5 - E5 - A5 - - . | G#5 - G#5 - E5 - B4 - | E5 - C#5 - E5 - A5 - | B5 - B5 - A5 - F#5 - | G#5 - B5 - G#5 - E5 - | A5> - - A5> - - A5! A5! | A5> - - - - - . .';s.horns(rd(T),'block',.97);s.keys(T,vel=.85)
    for k in(48,51,54,55,56):s.hit(k,1);s.say(k,'hey',.95);s.add('bass',k,.8,33,.95,'stac')
    d.line(57,'..XxXxXXXX....','..B.B.BBBB')
    return s.done('march anthem verse1 chorus line verse2 chorus stomp solo line anthem verse1 chorus stomp verse2 chorus line last',4)

class Snow(Ska):
    "the third-wave ska songs of ska.py, note for note, with the new drummer in the chair"
    FEEL={'off':('ska','open'),'tight':('skapunk','tight'),'double':('polka','wash'),'trad':('twotone','open'),'half':('half','ride'),'climb':('tribe','floor'),'ride':('ska','crash')}
    def __init__(s,*a):super().__init__(*a);s.style='snow';s.FEEL=dict(s.FEEL,double=('motown','wash')) if a[1]>1 else s.FEEL;s.d=Drummer(s,'gallop push answer clave cross sextet round late drop threes'.split(),'snow%d'%a[1]);s.k=0
    def beat(s,feel,a,b,fills=(),crash=(),big=None,bright=False,start=True):
        g,h=s.FEEL[feel];L={'bar':16,'half':8,'beat':4,'stop':4};F={}
        for n,z in dict(fills).items():
            if z in L:s.k+=1;F[n]=(L[z],'real' if s.k%2 else None)
            elif z=='flam':F[n]=(2,'flams')
        if feel=='double' and bright:h='crash'
        s.d.play(a,b,g,h,.85 if feel in('off','tight') and 'verse' in s.secs[-1]['name'] else 1.,F,crash,start,ghost=.8)
    def fill(s,n,size='bar',k=None,kick=True):s.d.fill(n*8+{'half':4,'beat':6}.get(size,0),{'half':8,'beat':4}.get(size,16),None,kick)
    def hit(s,k,d=1,vel=.97):New.hit(s,k,d,vel);[s.add('organ',k,.7,p,.6,'stac') for p in inv(s.H.pl(k),57,72,67)]
    guitars=New.guitars
def snow(n):
    s=Snow('ska',n);x=s.song();limbs(x['parts']);N={'verse1':'glead','verse2':'horns','hornbreak':'horns','solo':'glead horns','chorus1b':'glead horns','chorus2':'glead horns','last':'glead horns','chorus3':'glead horns','count':'glead','fill':'glead'}
    for q in x['sections']:q['tune']=N.get(q['name'],'glead');q['hard']=int(q['name'] in('fill','hornbreak','shoutbreak'))
    x['sport']=0;return x
ALL=dict(skate=skate,surf=surf,dirt=dirt,ice=ice,snow=lambda:snow(1),snow2=lambda:snow(3))
