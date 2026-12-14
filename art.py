from PIL import Image,ImageDraw,ImageFont
import zlib, functools
S=3
bg='#101419'; white='#f1f5fa'; muted='#9daaba'; mint='#42efcc'; edge='#303942'; dark='#10151c'
names=['Pro Controller','Switch Joy-Con','Switch 2 Joy-Con','Switch 2 Pro Controller','8BitDo Ultimate Bluetooth','8BitDo Ultimate 2 Bluetooth','8BitDo Pro 2','8BitDo Pro 3']
@functools.cache
def font(n,b):return ImageFont.truetype('DejaVuSans'+('-Bold' if b else '')+'.ttf',n*S)
def txt(x,y,t,n=18,c=None,b=0,a='lm'):d.text((x*S,y*S),t,font=font(n,b),fill=c if c is not None else white,anchor=a)
def box(x,y,w,h,c,r=0,o=None,k=1):d.rounded_rectangle(tuple(int(i*S) for i in (x,y,x+w,y+h)),r*S,c,o,k*S)
def dot(x,y,r,c,o=None,k=1):d.ellipse(tuple(int(i*S) for i in (x-r,y-r,x+r,y+r)),c,o,k*S)
def line(p,c,k):d.line([(x*S,y*S) for x,y in p],c,k*S,joint='curve')
def icon(x,y,i,c):
 if i in (1,2):
  for j in [-1,1]:
   box(x+j*8-6,y-14,12,28,c,5);dot(x+j*8,y+j*6,3,dark)
 else:
  box(x-18,y-10,36,17,c,8)
  for j in [-1,1]:line([(x+j*13,y-3),(x+j*16,y+10)],c,9);dot(x+j*16,y+10,4,c);dot(x+j*10,y-2,3,dark)
import controller
f=open('art.bin','wb');h=open('source/art.h','w')
def save(im):
 b=zlib.compress(im.convert('RGBA').tobytes(),5);print('{%d,%d},'%(f.tell(),len(b)),file=h);f.write(b)
print('static const unsigned assets[][2]={',file=h)

def key(x,t,y=676):
 if len(t)>1:
  box(x-21,y-13,42,26,white,7)
 else:dot(x,y,14,white)
 txt(x,y,t,16,canvas,1,'mm')
from icon import logo
mark=logo()
mark=mark.crop(mark.getbbox())
mark.thumbnail((48*S,46*S),Image.Resampling.LANCZOS)
def header(title):
 icon(75,49,0,white)
 txt(118,49,title,30)
 im.paste(mark,(1222*S-mark.width,49*S-mark.height//2),mark)
 for y in (92,632):box(38,y,1204,1,rule)
def prompt(x,k,t):
 key(x,k);txt(x+25,676,t,20)
# Independent paddle silhouettes. Coordinates also drive the pressed fill.
def paddle_span(row):
 t=(row-42)/42
 w=25 if abs(t)<.53 else 25*max(0,1-((abs(t)-.53)/.47)**2)**.5
 return round(9*t-w),round(9*t+w)
# Left and right shoulder glyphs float outside the controller.
def shoulders(center,i):
 for side,name in [(-1,'L'),(1,'R')]:
  x=center+323*side
  for y,t in [((235 if i>=3 else 302),'Z'+name),((303 if i>=3 else 376),name)]:
   dot(x,y,26,white)
   txt(x,y,t,19 if len(t)>1 else 21,canvas,1,'mm')
def rear_controls(center,i):
 shoulders(center,i)
 if i<3:return
 labels=('GL','GR') if i==3 else ('P2','P1')
 for side,label in zip((-1,1),labels):
  x=center+side*323
  y=402
  points=[((x+side*paddle_span(r)[k])*S,(y-42+r)*S)
          for k in (0,1) for r in (range(85) if k==0 else reversed(range(85)))]
  d.polygon(points,'#e2e5e8' if lightmode else '#393d42')
  d.line(points+[points[0]],'#7b838d' if lightmode else '#a3abb4',S,joint='curve')
  for dy in (-24,-20,20,24):
   dx=side*round(9*dy/42)
   line([(x+dx-8,y+dy),(x+dx+8,y+dy)],'#989fa8' if lightmode else '#727b84',1)
  txt(x,y,label,17,white,1,'mm')
  txt(x,y+65,'Rear',16,muted,0,'mm')
@functools.cache
def mini(j):return controller.model(j).resize((60*S,39*S),Image.Resampling.LANCZOS)
for number in range(34):
 lightmode=number>=17
 page=number%17
 canvas,white,muted,rule,thin,focus,accent=(
 ('#f7f7f7','#292929','#57585b','#808080','#d3d3d3','#04bdb4','#007976')
 if lightmode else
 ('#2d2d2d','#fafafa','#c8c8c8','#bababa','#515151','#42f2ce','#61f2d7'))
 i=page%8
 im=Image.new('RGB',(1280*S,720*S),canvas);d=ImageDraw.Draw(im)
 if 8<=page<16:
  controller.paint(im,i,640)
  rear_controls(640,i)
  header('Test Controller Buttons')
  txt(640,129,names[i],23,white,0,'mm')
  for j,x in enumerate((152,1128)):
   txt(x,225,['Left Stick','Right Stick'][j],21,white,0,'mm')
   dot(x,342,82,None,muted,2);dot(x,342,41,None,thin)
   line([(x-82,342),(x+82,342)],thin,1);line([(x,260),(x,424)],thin,1)
  box(64,513,1152,1,thin)
  for x,t in [(65,'Pressed'),(380,'Button History'),(972,'Hold Time')]:
   txt(x,542,t,18,muted)
  for x in (341,929):box(x,532,1,78,thin)
  prompt(71,'−','Check Drift');prompt(266,'+','Vibration')
  for x,k in [(452,'ZL'),(506,'ZR')]:
   dot(x,676,17,white);txt(x,676,k,14,canvas,1,'mm')
  txt(542,676,'Dead Zone',20)
  for x,t in [(991,'L'),(1032,'R'),(1073,'B')]:key(x,t)
  txt(1101,676,'Back',20)
 else:
  controller.paint(im,i,849)
  rear_controls(849,i)
  header('Select a Controller' if page!=16 else 'ZemTest Home')
  box(456,118,1,486,thin)
  for j,n in enumerate(names if page!=16 else ['Controller Test']):
   y=151+j*60
   if i==j:
    box(53,y-29,380,58,'#e3f7f5' if lightmode else '#203c3b',5,focus,4)
   elif j!=i+1:box(71,y-30,344,1,thin)
   thumb=mini(j)
   im.paste(thumb,(66*S,(y-19)*S),thumb)
   txt(137,y,n,20,accent if i==j else white)
  txt(849,559,names[i] if page!=16 else 'Test buttons and control sticks',25,white,0,'mm')
  prompt(767,'X','Dark Theme' if lightmode else 'Light Theme')
  prompt(972,'B' if page!=16 else '+','Back' if page!=16 else 'Exit')
  prompt(1100,'A','Test' if page!=16 else 'Open')
  icon(73,674,i,white);txt(113,676,'Player 1',18,muted)
 save(im.resize((1280,720),Image.Resampling.LANCZOS))
# Alpha stencil for the runtime ink animation.
im=Image.new("RGBA",(600*S,480*S),(0,0,0,0))
d=ImageDraw.Draw(im)
from icon import path
pts=[(x*S,y*S) for x,y in path]
d.polygon(pts,'#000000')
d.line(pts+[pts[0]],'#ffffff',5*S,joint='curve')
txt(290,410,'ZemTest',47,'#ffffff',1,'mm')
save(im.resize((600,480),Image.Resampling.LANCZOS))
print('};',file=h)
im=Image.new('L',(16*S*96,30*S));d=ImageDraw.Draw(im)
for j in range(96):txt(16*j+8,15,chr(32+j),19,255,1,'mm')
print('static const unsigned char atlas[]={'+','.join(map(str,im.resize((1536,30),Image.Resampling.LANCZOS).tobytes()))+'};',file=h)


print('static const signed char paddle[85][2]={'+','.join('{%d,%d}'%paddle_span(r) for r in range(85))+'};',file=h)
