"""The band's writer.   python compose.py ska 1 scores/ska.json   (style, number, file)
ska: a written song played by the arranger in ska.py; the number picks the song. reggae, dub: reggae.py, the number is a seed.

score = {style,seed,bpm,key,order:[section names as played],sections:[{name,bars,chords,key}],parts:{part:[[beat,dur,note,vel,art]..]},hooks}
Beats count from the start of the file, sections back to back in the order of `sections`; a name in `order` may come twice. A section's `key` is
its half steps from A major. Nothing starts before its section or is held past its end. A chord entry "D E" is two halves of a bar.

Articulations (render.py may ignore any it has no sample for):
 drums   ''  acc  ghost  flam  choke(crash, stop it after dur)     tom: 50 high, 47 mid, 43 floor     perc: General MIDI note
 bass    ''  stac  slide(into the note)  mute  leg
 gclean  up  down  mute(scratch)  ring        gdist  open  pm  stac
 glead   '' stac slide bend(from a tone below) vib fall; two notes together are an octave
 organ   bub  stac  hold     piano  stac
 horns   ''  stac  ten  acc  scoop  fall  doit  swell  grace     melodica '' stac ten scoop
 gang    shouted voices: note is null, the word is the articulation: one two three four hey oi go oh
"""
import json,sys
def compose(style,n):
    if style=='ska':
        from ska import Ska
        return Ska(style,n).song()
    import reggae; return reggae.compose(style,n)
if __name__=='__main__':
    x=compose(sys.argv[1],int(sys.argv[2])); w=x.pop('why',{})
    if '--why' in sys.argv:
        for k,v in x['hooks'].items(): print(f'{k:16}{v}\n{"":16}{w.get(k,"")}')
    json.dump(x,open(sys.argv[3],'w'),separators=(',',':')); print(sys.argv[3],sum(map(len,x['parts'].values())),'notes')
