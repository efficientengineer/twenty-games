// ---- the town
GROUND(1,``,`float a=ns(w*3.)*near,bk=smoothstep(hw-9.,hw-8.6,ax);c=mix(vec3(.43,.44,.48),vec3(.76,.74,.73),bk)*(.93+.12*a);vec2 J=abs(fract(w/vec2(5.,5.))-.5);float jl=max(1.-smoothstep(.0,.012+fw.x/5.,.5-J.x),1.-smoothstep(0.,.012+fw.y/5.,.5-J.y))*near;c*=1.-jl*.32*(.35+bk*.65);
 float da=step(.45,fract(w.y/9.));c=mix(c,vec3(.98,.80,.16),ln(w.x,.13,fw.x)*da*.9);c=mix(c,vec3(.93),ln(ax-hw+10.,.14,fw.x)*.9);c*=1.-t*.10;`);
