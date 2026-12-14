"""Supersampled controller models and visible shoulder spans for libnx."""
import functools
from PIL import Image,ImageDraw,ImageChops,ImageFilter,ImageFont
S=3
size=(560*S,360*S)
def pt(x,y):return (round((280+x)*S),round((y-160)*S))
def rect(x,y,w,h):return (*pt(x,y),*pt(x+w,y+h))
def blank():return Image.new('L',size)
def curve(start,*segs):
    p=[start]
    for a,b,e in segs:
        q=p[-1]
        for j in range(1,51):
            t=j/50;u=1-t
            p.append(tuple(q[k]*u**3+3*a[k]*t*u*u+3*b[k]*t*t*u+e[k]*t**3 for k in (0,1)))
    return p
def mask(points):
    m=blank();ImageDraw.Draw(m).polygon([pt(*p) for p in points],255);return m
def rounded(x,y,w,h,r):
    m=blank();ImageDraw.Draw(m).rounded_rectangle(rect(x,y,w,h),r*S,255);return m
def material(im,m,c):
    # One hairline edge keeps the silhouette legible on both backgrounds.
    im.paste('#68717d',(0,0,*size),m)
    im.paste(c,(0,0,*size),m.filter(ImageFilter.MinFilter(7)))
def body(i):
    if i>=6:
        half=curve((0,221),((79,221),(132,183),(182,220)),((227,252),(231,392),(219,449)),((206,517),(145,490),(124,430)),((116,411),(90,420),(64,415)),((34,405),(27,395),(0,395)))
    elif i>=4:
        half=curve((0,214),((70,214),(109,188),(165,213)),((221,232),(230,381),(217,453)),((204,519),(151,487),(123,424)),((99,376),(56,406),(0,400)))
    else:
        half=curve((0,207),((52,207),(115,184),(164,208)),((206,232),(228,365),(230,422)),((232,509),(177,510),(136,444)),((114,409),(104,400),(74,397)),((40,392),(20,396),(0,396)))
    return mask(half+[(-x,y) for x,y in reversed(half)])
@functools.lru_cache(None)
def model(i):
    im=Image.new('RGBA',size);d=ImageDraw.Draw(im)
    joy=i in (1,2);retro=i>=6
    accent=['#8ea6b3','#22cce6','#58c9ff','#d0d2d7','#948889','#c499ff','#932e42','#0b968f'][i]
    base=['#363d48','','','#292c30','#e4e1da','#494165','#a59f9f','#ebe4d6'][i]
    def dot(x,y,r,c):d.ellipse(rect(x-r,y-r,2*r,2*r),c)
    def box(x,y,w,h,r,c):d.rounded_rectangle(rect(x,y,w,h),round(r*S),c)
    def text(x,y,t,n,c,b=False):
        f=ImageFont.truetype('DejaVuSans'+('-Bold' if b else '')+'.ttf',n*S)
        d.text(pt(x,y),t,font=f,fill=c,anchor='mm')
    def button(x,y,r,t,c):
        dot(x,y,r+1,'#66707c')
        dot(x,y,r,'#161a21')
        text(x,y,t,15 if r>15 else 11,c,True)
    def stick(x,y,a):
        for radius,color in [(43,'#101319'),(40,a),(37,'#14181e'),(30,'#67717f'),(29,'#303743')]:
            dot(x,y,radius,color)
    if joy:
        shell=blank()
        for s in (-1,1):
            hue=accent if s<0 else ('#ff543e' if i==1 else '#ff8849')
            p=curve((85,204),((127,204),(196,187),(202,257)),((204,312),(203,394),(202,437)),((202,500),(149,493),(85,493)))
            panel=mask([(x*s,y) for x,y in p])
            shell=ImageChops.lighter(shell,panel)
            material(im,panel,hue if i==1 else '#34363b')
            box(76 if s>0 else -86,209,10,278,3,'#101319')
            box(82 if s>0 else -86,214,4,268,2,hue)
            for yy in (256,406):box(73 if s>0 else -79,yy,6,36,2,'#646972')
            for j in range(4):dot(80*s,330+j*11,2.3,'#8de766' if not j else '#393f43')
            if s>0:dot(118,453,14,'#c0c5ca');button(118,453,11,'⌂','white')
            else:box(-131,441,24,24,4,'#24272c');dot(-119,453,8,'#0d1013')
    else:
        shell=body(i)
        material(im,shell,base)
        for s in (-1,1):
            seam=curve((201 if i<4 else 212,295),((209,365),(136,361),(106,411)))
            grip=ImageChops.multiply(shell,mask([(s*x,y) for x,y in seam+[(99,502),(240,502),(240,285)]]))
            material(im,grip,['#303641','','','#1b1c21','#d5d2cd','#403757','#7e7a80','#d3ccc1'][i])
        box(-43,260,21,21,5,'#18191e');dot(-32,270,7,'#08090b')
        dot(32,270,14,'#a7abb0');button(32,270,11,'⌂','white')
        if i>=4:
            text(0,310,'8BitDo',15,'#686369' if i in (4,6,7) else '#d4cbe6',True)
            for j in range(3):dot(-10+10*j,335,2,'#dededf' if j==0 else '#67666b')
        else:
            for j in range(4):dot(-16+11*j,353,2,'#b8ed8e' if not j else '#16171b')
            if i==3:button(33,311,11,'C','white')
    for s in (-1,1):
        mx=(100 if joy else 54)*s
        if joy:
            box(mx-10,228,20,6,1,'#0a0a0e')
            if s>0:box(mx-3,221,6,20,1,'#0a0a0e')
        else:button(mx,235,12,'+' if s>0 else '−','#edeef2')
    stick(-78 if retro else -140,356 if retro else 287,accent)
    stick(140 if joy else 78,390 if joy else 356,'#ff8448' if i==2 else '#ff6957' if i==1 else accent)
    cx,cy=(-140,390) if joy else (-140,287) if retro else (-78,356)
    if not joy:
        for dy,w,c in [(0,28,'#606975'),(0,26,'#171b22')]:
            box(cx-41,cy+dy-w/2,82,w,4,c);box(cx-w/2,cy+dy-41,w,82,4,c)

    for j,(dx,dy) in enumerate([(1,0),(0,1),(0,-1),(-1,0)]):
        button(140+32*dx,287+32*dy,16,'ABXY'[j],['#ff879a','#ffdf87','#94caff','#78edbd'][j] if i>=4 else '#f4f4f5')
        if joy:button(cx+29*dx,cy+29*dy,14,'▶▼▲◀'[j],'#e5e6eb')
        else:text(cx+29*dx,cy+29*dy,'▶▼▲◀'[j],9,'#878990')
    if joy:
        # Bring the two Joy-Con halves closer together.
        def compact(layer):
            out=Image.new(layer.mode,layer.size)
            for j in range(2):
                start=j*280*S
                half=layer.crop((start,0,start+280*S,360*S))
                out.paste(half,(start+(1-2*j)*36*S,0),half)
            return out
        im=compact(im)
    return im
def paint(canvas,i,center=640):
    im=model(i)
    canvas.paste(im,((center-280)*S,160*S),im)
