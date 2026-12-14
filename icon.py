path=[(201,89),(428,89),(417,143),(271,286),(391,286),(378,347),(151,347),(162,292),(308,149),(188,149)]
from PIL import Image,ImageDraw
import math
def render():
    s=6
    im=Image.new('RGB',(256*s,256*s),'#0d1020')
    d=ImageDraw.Draw(im)
    teal,red='#00d6cb','#ff4361'
    def points(p): return [(round(x*s),round(y*s)) for x,y in p]
    def curve(p):
        return [tuple(sum(w*v for w,v in zip(((1-t)**3,3*t*(1-t)**2,3*t*t*(1-t),t**3),axis)) for axis in zip(*p)) for t in (k/100 for k in range(101))]
    for flip,c in [(False,teal),(True,red)]:
        def tr(x,y):return (256-x,256-y) if flip else (x,y)
        wave=curve([(0,149),(50,161),(19,211),(81,219)])+curve([(81,219),(122,223),(162,217),(185,256)])
        d.polygon(points([tr(*p) for p in wave+[(0,256)]]),c)
        for x,y,r in [(15,128,6),(5,109,2.5),(183,224,4)]:
            x,y=tr(x,y)
            d.ellipse(((x-r)*s,(y-r)*s,(x+r)*s,(y+r)*s),c)
    mark=logo()
    im.paste(mark,(0,0),mark)
    mark=mark.crop(mark.getbbox())
    mark.thumbnail((512,512),Image.Resampling.LANCZOS)
    mark.save('assets/ZemTest.png')
    im.resize((256,256),Image.Resampling.LANCZOS).save('assets/icon.jpg',quality=97,subsampling=0,progressive=False)

def logo():
    s=6
    teal,red='#00d6cb','#ff4361'
    im=Image.new('RGBA',(256*s,256*s))
    d=ImageDraw.Draw(im)
    def points(p): return [(round(x*s),round(y*s)) for x,y in p]
    p=points([(128+(x-289.5)*.614,128+(y-218)*.614) for x,y in path])
    mask=Image.new('L',im.size)
    ImageDraw.Draw(mask).polygon(p,255)
    z=Image.new('RGB',im.size,teal)
    ImageDraw.Draw(z).polygon(points([(x,128+8*math.sin((x-25)/23)) for x in range(257)]+[(256,256),(0,256)]),red)
    im.paste(z,mask=mask)
    d.line(p[-1:]+p+[p[0]],'#0d1020',13*s,joint='curve')
    d.line(p[-1:]+p+[p[0]],'white',6*s,joint='curve')
    return im

if __name__=='__main__':render()
