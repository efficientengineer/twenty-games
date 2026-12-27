// ---- snow
GROUND(0,`if(l<60.)d.x+=(1.-smoothstep(12.,60.,l))*.07*sin(w.x*9.)*(1.-t);`,`float st=1.-smoothstep(.72,.9,n.y);c=mix(vec3(.95,.97,1.),vec3(.60,.70,.84),st*.8);float rk=1.-smoothstep(.30,.42,n.y);if(rk>0.){float b=.5+.5*sin(y*1.1+sin(w.x*.35+w.y*.21)*1.6);c=mix(c,mix(vec3(.25,.23,.32),vec3(.42,.37,.44),b*b),rk);}c*=1.-t*vec3(.52,.25,.05)*(.72+.28*smoothstep(.6,1.,T));`);
