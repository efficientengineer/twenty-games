// Owner: net.c
#pragma once
// A person's own machine holds the same Match and runs the same p_step ahead of the server. Three ways to tell it what it can't know:
// 1. its own player, ride and the few numbers about the whole match: word by word, each one in every packet until a packet that carried it is confirmed. So one packet is always enough to be exact again
// 2. everything with an Obj: whole, when its ver changed. Units and vehicles: when what the other end must be drawing is wrong enough to notice. The worst first, until the packet is full
// 3. events: the important ones until confirmed, the rest once
#define OWN 512   // words of 1, room for
#define RING 32
#define PKU 96    // things a packet
#define NKO (NP*4+NLV+1+NCR+NTL+NBM+NSTRIKE+NMINE+NV+NICE+NSHOT+NP*NBOMB+NMISS+NFIRE) // Obj places in all
#define VER 3     // goes up when a page and a server of different age must not talk
typedef struct{u16 x,z;i8 vx,vz;u8 hp,meta;u32 at;u16 seq;u8 known,conf;u16 id,ids;}Known; // known: 0 no, 1 sent or confirmed, 2 lost
typedef struct{u16 seq;u8 on,off,cnp,n;u16 ids;}KnownO; // on: the page may have it. off: the last word was that it's gone. cnp, n, ids: of an ice strip how many points arrived, which strip, since which packet
typedef struct{u32 at[MAXU];u16 ver[MAXU],seq[MAXU],fseq[MAXU],ids[MAXU];u8 conf[MAXU],meta[MAXU],hp[MAXU],has[MAXU];}Ku; // units: which ver of Trk the page has, 0 none or lost. seq, fseq: the last packet with it, and with more than its health. conf: a packet since ids arrived, so the page knows what it is
typedef struct{u16 seq,n;u8 used,ne;u16 s[PKU];u8 v[PKU];u32 e[8];}Sent;
typedef struct{u16 out,in,ackd;u32 inBits,bytes,sent,nunit,lost,full;u8 any,anyAck,lag;int nu;u32 evAt,rel[32];u8 nrel;u32 img[OWN];u16 chg[OWN];Sent r[RING];Ku u;Known k[NV+NP];KnownO o[NKO];u32 ov[NKO+7];float pri[MAXU+NV+NP+NKO];}Link; // chg: the first packet with what the word is now. ov: which ver of an Obj the page has, plus 0x10000 when that packet got lost
typedef struct{Match m;u32 img[OWN];u32 step,last,own,world,sync;u16 out,in;u32 inBits;u8 any,seat,depth,over;In h[128];V3 hp[128],err;float maxErr,sumErr;u32 nErr,snaps,nEv,seen[64];Ev ev[64];}Client; // own: the tick its own step lands on. world: the tick everything else is drawn at. over: ran out of the buffer. ev: what came in, nEv of them so far
void l_init(Link*l);int l_write(Match*m,Link*l,int p,u8*buf,int cap);int l_read(Match*m,Link*l,int p,const u8*buf,int len); // buf holds 1400: the first packets are longer, until one is confirmed
void c_init(Client*c,int seat);void c_step(Client*c,In in);int c_write(Client*c,u8*buf);void c_read(Client*c,const u8*buf,int len);u32 net_version(void);
