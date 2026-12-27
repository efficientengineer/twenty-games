"""Real drummers' fills and feel, taken once from the Groove MIDI Dataset (Google Magenta, CC BY 4.0) into fills.json.
python groove.py <folder with info.csv>      the zip: storage.googleapis.com/magentadata/datasets/groove/groove-v1.0.0-midionly.zip   needs `pip install mido`
fills: [style, bpm, [[place in sixteenths, k|s|h|m|f|c, velocity 0..1, how late in ms]..]], one bar each. feel: the punk beats' usual velocity and lateness per limb and place."""
import csv,json,sys,collections
import numpy as np
MAP={36:'k',38:'s',40:'s',37:'s',48:'h',50:'h',45:'m',47:'m',43:'f',58:'f',41:'f',49:'c',55:'c',57:'c',52:'c',42:'x',22:'x',46:'o',26:'o',51:'r',59:'r',53:'r'}
def load(f):
    import mido
    m=mido.MidiFile(f);o=[]
    for tr in m.tracks:
        t=0
        for e in tr:
            t+=e.time
            if e.type=='note_on' and e.velocity>0 and e.note in MAP:o.append((t/m.ticks_per_beat*4,MAP[e.note],e.velocity/127))
    return sorted(o)
def main(D):
    R=list(csv.DictReader(open(D+'/info.csv')));F=[];seen=set();V=collections.defaultdict(list)
    for r in R:
        if r['time_signature']!='4-4':continue
        st=r['style'].split('/')[0];bpm=float(r['bpm']);ms=15000/bpm
        if st=='punk' and r['beat_type']=='beat' and float(r['duration'])>60 and bpm!=144:
            for t,k,v in load(D+'/'+r['midi_filename']):
                q=round(t)
                if abs(t-q)<.3:V[k+str(q%16)].append((v,(t-q)*ms))
        if r['beat_type']!='fill' or st not in('punk','rock','soul','hiphop'):continue
        e=[x for x in load(D+'/'+r['midi_filename']) if x[1] in 'kshmfc' and x[0]<15.7]
        d=[x for x in e if x[1] in 'shmf' and x[2]>.3]
        if len(d)<5:continue
        best=min(((np.mean([abs(((t-o)*g/16)-round((t-o)*g/16))*16/g for t,_,_ in e])*(1.25 if g>16 else 1),g,o) for g in(16,24) for o in np.arange(-.4,.41,.1)))
        if best[0]>.17:continue
        _,g,o=best;L=[]
        for t,k,v in e:
            q=round((t-o)*g/16)*16/g
            if 0<=q<16:L.append([round(q,3),k,round(v,2),round(float((t-o-q)*ms))])
        key=tuple(sorted((x[0],x[1]) for x in L if x[1]!='k'))
        if key in seen:continue
        seen.add(key);F.append([st+('3' if g==24 else ''),int(bpm),L])
    feel={k:[round(float(np.median([a for a,_ in v])),2),round(float(np.median([b for _,b in v])),1)] for k,v in V.items() if len(v)>20}
    json.dump(dict(fills=F,feel=feel),open('fills.json','w'),separators=(',',':'));print(len(F),'fills',collections.Counter(f[0] for f in F));print({k:feel[k] for k in sorted(feel)})
    for f in F[:60]:print(f[0],f[1],''.join((lambda c:c[0][1].upper() if c and c[0][2]>.8 else c[0][1] if c else '.')([x for x in f[2] if x[1]!='k' and int(x[0])==q]) for q in range(16)),'k:'+''.join('k' if any(x[1]=='k' and int(x[0])==q for x in f[2]) else '.' for q in range(16)))
if __name__=='__main__':main(sys.argv[1])
