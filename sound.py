"""Original stereo splash cue. Only Python's standard library is required."""
from math import pi,sin,cos,exp,sqrt,tanh
from random import Random
import wave,struct
rng=Random(603)
R=48000
N=R*34//10
L,Rt=[0.]*N,[0.]*N
def add(i,v,p):
    L[i]+=v*sqrt((1-p)*.5)
    Rt[i]+=v*sqrt((1+p)*.5)
def wash(start,duration,attack,amp,f1,f2,pan,end):
    # Moving band-pass filter for the body of a wave.
    first=int(start*R)
    x1=x2=y1=y2=0.
    for i in range(first,min(N,first+int(duration*R))):
        t=(i-first)/(duration*R)
        env=sin(pi*.5*t/attack)**2 if t<attack else cos(pi*.5*(t-attack)/(1-attack))**3
        w=2*pi*f1*(f2/f1)**t/R
        a=sin(w)*.55
        x=rng.uniform(-1,1)
        y=(a*(x-x2)+2*cos(w)*y1-(1-a)*y2)/(1+a)
        x2,x1,y2,y1=x1,x,y1,y
        add(i,amp*y*env/sqrt(w),pan+(end-pan)*t)
def bubble(start,hz,life,amp,pan,sweep):
    first=int(start*R)
    phase=0
    for i in range(first,min(N,first+int(life*R))):
        t=(i-first)/(life*R)
        phase+=2*pi*hz*(1+sweep*(1-exp(-4*t)))/R
        env=(1-exp(-50*t))*exp(-6*t)*(1-t)
        add(i,amp*env*(sin(phase)+.18*sin(2.03*phase)),pan)
# Opposing currents converge on the Z.
wash(.03,1.25,.72,.16,145,940,-.86,.12)
wash(.18,1.15,.66,.16,225,1060,.88,-.12)
wash(.24,1.03,.71,.035,720,2700,-.25,.24)
for t,f,p in [(.14,315,-.44),(.37,415,.45),(.61,520,-.4)]:
    bubble(t,f,.26,.085,p,.65)
# Wet impact with a short pitched body, spray and rolling surf.
bubble(1.015,205,.46,.31,0,-.72)
bubble(1.038,289,.32,.21,-.12,.48)
wash(.995,.51,.16,.38,560,185,0,.1)
wash(1.015,.72,.16,.18,2500,880,-.1,-.87)
wash(1.042,.76,.16,.19,2200,590,.14,.85)
wash(1.13,1.36,.34,.19,330,135,-.5,.56)
wash(1.21,1.13,.32,.13,1520,480,.63,-.46)
# Falling sheet of ink, then the last drops.
wash(2.03,1.14,.4,.125,460,1280,-.75,.65)
wash(2.15,1.06,.38,.10,1250,290,.75,-.6)
for start,span,count,gain in [(.22,.78,55,.055),(1.02,.89,290,.085),(2.31,.72,75,.048)]:
    for j in range(count):
        u=rng.random()**1.6
        f=10**rng.uniform(2.44,3.39)
        bubble(start+span*u,f,rng.uniform(.045,.15),gain*(1-.75*u)*rng.uniform(.3,1),rng.uniform(-.9,.9),rng.uniform(.08,.75))
for t,f,p in [(2.64,329,-.51),(2.79,414,.57),(2.96,492,-.14),(3.12,657,.31)]:
    bubble(t,f,.26,.1,p,.34)
# A soft D major add9 pad with a gently detuned stereo double.
def bloom(start,life,hz,level,pan,attack):
    n=int(start*R)
    for i in range(n,min(N,n+int(life*R))):
        t=(i-n)/R
        env=sin(pi*.5*min(t/attack,1))**2*cos(pi*.5*t/life)**2
        phase=2*pi*hz*t+.035*sin(2*pi*3*t)
        tone=sin(phase)+.14*sin(2*phase+.2)+.036*sin(3*phase)
        add(i,level*env*tone,pan)
for t,hz,vol,p in [(.02,293.665,.08,-.2),(.14,440,.068,.35),(.36,554.365,.046,-.39),(.73,659.255,.044,.46),(1,587.33,.058,-.16)]:
    bloom(t,3.39-t,hz,vol,p,.62)
    bloom(t+.035,3.34-t,hz*1.002,vol*.44,-p,.71)
for t,hz,p in [(1.01,880,-.42),(1.19,1108.73,.26),(1.39,1318.51,.48),(2.28,587.33,-.24),(2.52,880,.32),(2.76,1174.66,-.18)]:
    bloom(t,min(1.52,3.38-t),hz,.042,p,.082)
# Decorrelated room reflections and a gentle high frequency roll-off.
for d,amount in [(1423,.09),(2101,.081),(2957,.071),(3671,.065),(4861,.049),(6043,.036),(7727,.028)]:
    for i in range(d+71,N):
        L[i]+=amount*Rt[i-d]
        Rt[i]+=amount*L[i-d-71]
for ch in (L,Rt):
    a=b=0.
    for i,v in enumerate(ch):
        a+=.38*(v-a)
        b+=.38*(a-b)
        ch[i]=b*sin(pi*.5*min(1,(N-i)/15840))**2
with wave.open('assets/ink.wav','wb') as w:
    w.setparams((2,2,R,0,'NONE',''))
    w.writeframes(b''.join(struct.pack('<hh',*(round(25400*tanh(v*.91)*min(1,(N-i)/2500)) for v in pair)) for i,pair in enumerate(zip(L,Rt))))
