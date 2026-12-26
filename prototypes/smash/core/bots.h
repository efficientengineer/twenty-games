// Owner: bots.c
#pragma once
// a weapon as bots weigh it: what it does a second at a distance
typedef struct{float q,rate,range,bot,fat,rad,v0,sp,sv,vs[2],lift,grav;u8 k,far,lob;}BotG;
// what a bot has in mind. All ...T are moments
typedef struct{Tgt T,hu,dt,at,lk;BotG g[2],e[2];     // T: whom it fights. hu: whom it hunts (T_FOOT: a player wherever they sit, T_TRAIN: the runaway crate). dt: throw the special dk at this. at: shoot at this first, until atT. lk: whom it leaps on. g e: its weapons and those of T
  Path w;P2 wa,wb,fp,fc,q,nx,ft,en,iq;V3 ice0,lp,go;      // w: the way over roads, then what wayPt says. fp: where it backs off to, fc: where it flees to. q: steer there now, nx: and then there. ft: where the fight wants it. iq ice0: the ice it lays goes there, began here. lp: it leaps there. go: a ball rolls that way until goT
  float fd,qr,cap,ay,loY,trTo,ex,ey,ew,hp0,val,lpY,lpP,lpC,dz,ds,ex2; // fd: the distance it fights at. qr: how wide round q. cap: not faster than this. ay: fly this high. ex ey ew: how far off its hand is
  float dmT,pkT,qT,otT,ctT,cnT,tnT,dkT,gkT,hkT,hcT,hnT,dfT,fnT,feT,flT,fcT,odT,ktT,stT,revT,stuT,upT,icT,icB,icN,fiT,fiB,fiC,grT,ropeT,aqT,iqT,nsT,stlT,TT,gwT,atT,shT,mnT,iT,dtT,stiT,stiE,swkT,swdT,goT,pyT,hbT,dgT,prT,nfT,lpT,dcT,dcD,dueT,restT,swB,hopT,pilT,arT,spiT;
  i16 og,k,goal,wn,cw,sb;u16 swk;                      // og: what it wants, goal: where it goes now. 0 to 7 a base, 100+ a place, 200+ a crate over a jump, 300 the train, 400 hu, 500 away to fp. k: the point of the way it is at, wn: so many of them on roads. sb: the base its strike is for
  i8 od,hd,trD,hs,sd,sf;u8 ng,ne,Tn,skill,tl,tc,sj,way,mv,dg,sg,isF,qo,nxOn,hi,lo,sh,bs,rm,sk,hon,trI,pun,rope,dk,dh,swL,ride,lpS,lpD,nf,rest,sho,spin,lay,dout,one,spw;}BotP; // way: it has one. mv: MV_. isF: q comes from the fight. nxOn: there is an nx. en: where the way ends. hi: 1 fly at ay, 2 it is right there. lo: over something at height loY it stays low. qo: go round q
enum{MV_NO,MV_GO,MV_STOP,MV_BRAKE,MV_ON,MV_CHASE};     // STOP: until it stands, then Space. BRAKE: Space. ON: gas, straight on
